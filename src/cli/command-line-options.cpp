#include "calculator-client/cli/command-line-options.h"

#include <utility>

namespace CalculatorClient::Cli {

const std::string& CommandLineOptions::host() const noexcept {
  return host_;
}

const std::string& CommandLineOptions::port() const noexcept {
  return port_;
}

const std::string& CommandLineOptions::operation() const noexcept {
  return operation_;
}

const std::vector<std::int64_t>& CommandLineOptions::operands() const noexcept {
  return operands_;
}

const std::optional<std::string>& CommandLineOptions::raw_json() const noexcept {
  return raw_json_;
}

const std::optional<std::string>& CommandLineOptions::request_id() const noexcept {
  return request_id_;
}

std::chrono::milliseconds CommandLineOptions::timeout() const noexcept {
  return timeout_;
}

bool CommandLineOptions::debug_enabled() const noexcept {
  return debug_enabled_;
}

bool CommandLineOptions::help_requested() const noexcept {
  return help_requested_;
}

void CommandLineOptions::set_host(std::string value) {
  host_ = std::move(value);
}

void CommandLineOptions::set_port(std::string value) {
  port_ = std::move(value);
}

void CommandLineOptions::set_operation(std::string value) {
  operation_ = std::move(value);
}

void CommandLineOptions::set_operands(std::vector<std::int64_t> value) {
  operands_ = std::move(value);
}

void CommandLineOptions::set_raw_json(std::optional<std::string> value) {
  raw_json_ = std::move(value);
}

void CommandLineOptions::set_request_id(std::optional<std::string> value) {
  request_id_ = std::move(value);
}

void CommandLineOptions::set_timeout(const std::chrono::milliseconds value) noexcept {
  timeout_ = value;
}

void CommandLineOptions::set_debug_enabled(const bool value) noexcept {
  debug_enabled_ = value;
}

void CommandLineOptions::set_help_requested(const bool value) noexcept {
  help_requested_ = value;
}

}  // namespace CalculatorClient::Cli
