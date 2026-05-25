#include "calculator-client/cli/command-line-parser.h"

#include <charconv>
#include <chrono>
#include <sstream>
#include <string_view>

#include "calculator-client/errors/client-error.h"
#include "calculator-protocol/codes/status-code.h"

namespace CalculatorClient::Cli {

using CalculatorProtocol::Codes::StatusCode;
using Errors::ClientError;

namespace {

std::int64_t parse_int64(const std::string_view text, const std::string_view option_name) {
  std::int64_t value{};
  const auto* begin = text.data();
  const auto* end = text.data() + text.size();

  if (const auto [ptr, ec] = std::from_chars(begin, end, value); ec != std::errc{} || ptr != end) {
    throw ClientError{StatusCode::CLIENT_CONFIGURATION_ERROR,
                      "invalid integer value for " + std::string(option_name) + ": " + std::string(text)};
  }

  return value;
}

std::uint32_t parse_uint32(const std::string_view text, const std::string_view option_name) {
  std::uint32_t value{};
  const auto* begin = text.data();
  const auto* end = text.data() + text.size();

  if (const auto [ptr, ec] = std::from_chars(begin, end, value); ec != std::errc{} || ptr != end) {
    throw ClientError{StatusCode::CLIENT_CONFIGURATION_ERROR,
                      "invalid unsigned integer value for " + std::string(option_name) + ": " + std::string(text)};
  }

  return value;
}

std::string require_value(const std::vector<std::string>& tokens, std::size_t& index, const std::string& option) {
  if (index + 1 >= tokens.size()) {
    throw ClientError{StatusCode::CLIENT_CONFIGURATION_ERROR, "missing value for option " + option};
  }
  ++index;
  return tokens[index];
}

bool is_option(const std::string& token) {
  return token.rfind("--", 0) == 0;
}

}  // namespace

CommandLineOptions CommandLineParser::parse(int argc, char** argv) {
  std::vector<std::string> tokens;
  tokens.reserve(static_cast<std::size_t>(argc));

  for (int index = 0; index < argc; ++index) {
    tokens.emplace_back(argv[index]);
  }

  return parse_tokens(tokens);
}

CommandLineOptions CommandLineParser::parse_tokens(const std::vector<std::string>& tokens) {
  CommandLineOptions options;

  for (std::size_t index = 1; index < tokens.size(); ++index) {
    const auto& token = tokens[index];

    if (token == "--help" || token == "-h") {
      options.set_help_requested(true);
      continue;
    }

    if (token == "--host") {
      options.set_host(require_value(tokens, index, token));
      continue;
    }

    if (token == "--port") {
      options.set_port(require_value(tokens, index, token));
      continue;
    }

    if (token == "--operation" || token == "--op") {
      options.set_operation(require_value(tokens, index, token));
      continue;
    }

    if (token == "--request-id") {
      options.set_request_id(require_value(tokens, index, token));
      continue;
    }

    if (token == "--timeout-ms") {
      const auto value = parse_uint32(require_value(tokens, index, token), token);
      options.set_timeout(std::chrono::milliseconds{value});
      continue;
    }

    if (token == "--debug") {
      options.set_debug_enabled(true);
      continue;
    }

    if (token == "--json") {
      options.set_raw_json(require_value(tokens, index, token));
      continue;
    }

    if (token == "--operands") {
      std::vector<std::int64_t> operands;
      while (index + 1 < tokens.size() && !is_option(tokens[index + 1])) {
        ++index;
        operands.push_back(parse_int64(tokens[index], token));
      }

      if (operands.empty()) {
        throw ClientError{StatusCode::CLIENT_CONFIGURATION_ERROR, "--operands requires at least one value"};
      }

      options.set_operands(std::move(operands));
      continue;
    }

    throw ClientError{StatusCode::CLIENT_CONFIGURATION_ERROR, "unknown option: " + token};
  }

  if (!options.help_requested() && !options.raw_json().has_value()) {
    if (options.operation().empty()) {
      throw ClientError{StatusCode::CLIENT_CONFIGURATION_ERROR, "--operation is required when --json is not used"};
    }
    if (options.operands().empty()) {
      throw ClientError{StatusCode::CLIENT_CONFIGURATION_ERROR, "--operands is required when --json is not used"};
    }
  }

  return options;
}

std::string CommandLineParser::help_text(const std::string& executable_name) {
  std::ostringstream output;
  output << "Usage:\n"
         << "  " << executable_name << " --host 127.0.0.1 --port 5555 --operation add --operands 1 2\n"
         << "  " << executable_name << " --host 127.0.0.1 --port 5555 --json '<request-json>'\n\n"
         << "Options:\n"
         << "  --host <host>             Server host. Default: 127.0.0.1\n"
         << "  --port <port>             Server port. Default: 5555\n"
         << "  --operation, --op <name>  Operation: add, sub, mul, div, pow, fact\n"
         << "  --operands <values...>    Integer operands\n"
         << "  --request-id <id>         Custom request id\n"
         << "  --timeout-ms <ms>         Client transport timeout. Default: 5000\n"
         << "  --debug                   Request debug metadata from server\n"
         << "  --json <json>             Raw protocol request JSON\n"
         << "  --help, -h                Show this help\n";
  return output.str();
}

}  // namespace CalculatorClient::Cli
