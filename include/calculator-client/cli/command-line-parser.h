#pragma once

#include <string>
#include <vector>

#include "calculator-client/cli/command-line-options.h"

namespace CalculatorClient::Cli {

class CommandLineParser {
 public:
  static CommandLineOptions parse(int argc, char** argv);
  static std::string help_text(const std::string& executable_name);

 private:
  static CommandLineOptions parse_tokens(const std::vector<std::string>& tokens);
};

}  // namespace CalculatorClient::Cli
