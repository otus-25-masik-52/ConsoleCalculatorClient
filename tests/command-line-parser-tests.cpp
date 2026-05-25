#include <gtest/gtest.h>

#include <array>

#include "calculator-client/cli/command-line-parser.h"
#include "calculator-client/errors/client-error.h"

namespace {

CalculatorClient::Cli::CommandLineOptions parse(const std::vector<std::string>& args) {
  std::vector<char*> argv;
  argv.reserve(args.size());
  for (const auto& arg : args) {
    argv.push_back(const_cast<char*>(arg.c_str()));
  }
  return CalculatorClient::Cli::CommandLineParser::parse(static_cast<int>(argv.size()), argv.data());
}

}  // namespace

TEST(CommandLineParserTests, ParsesNormalRequest) {
  const auto options = parse({"calculator_client", "--host", "localhost", "--port", "5555", "--operation", "add",
                              "--operands", "1", "2", "--debug"});

  EXPECT_EQ(options.host(), "localhost");
  EXPECT_EQ(options.port(), "5555");
  EXPECT_EQ(options.operation(), "add");
  ASSERT_EQ(options.operands().size(), 2U);
  EXPECT_EQ(options.operands()[0], 1);
  EXPECT_EQ(options.operands()[1], 2);
  EXPECT_TRUE(options.debug_enabled());
}

TEST(CommandLineParserTests, ParsesRawJsonRequest) {
  const auto options = parse({"calculator_client", "--json", "{\"protocol_version\":1}"});

  ASSERT_TRUE(options.raw_json().has_value());
  EXPECT_EQ(*options.raw_json(), "{\"protocol_version\":1}");
}

TEST(CommandLineParserTests, RequiresOperationWithoutRawJson) {
  EXPECT_THROW(parse({"calculator_client", "--operands", "1", "2"}), CalculatorClient::Errors::ClientError);
}
