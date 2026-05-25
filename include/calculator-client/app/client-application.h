#pragma once

#include <string>

#include "calculator-client/cli/command-line-options.h"
#include "calculator-protocol/models/calculation-request.h"
#include "calculator-protocol/models/calculation-response.h"

namespace CalculatorClient::App {

class ClientApplication {
 public:
  [[nodiscard]] static int run(const Cli::CommandLineOptions& options);

 private:
  static CalculatorProtocol::Models::CalculationRequest build_request(const Cli::CommandLineOptions& options);
  static std::string make_request_id();
  static void print_response(const CalculatorProtocol::Models::CalculationResponse& response);
};

}  // namespace CalculatorClient::App
