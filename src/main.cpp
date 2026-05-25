#include "calculator-client/app/client-application.h"
#include "calculator-client/cli/command-line-parser.h"
#include "calculator-client/errors/client-error.h"

#include "calculator-protocol/errors/protocol-error.h"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  try {
    const auto options = CalculatorClient::Cli::CommandLineParser::parse(argc, argv);

    if (options.help_requested()) {
      const std::string executable_name = argc > 0 ? argv[0] : "calculator_client";
      std::cout << CalculatorClient::Cli::CommandLineParser::help_text(executable_name);
      return 0;
    }

    const CalculatorClient::App::ClientApplication application;
    return application.run(options);
  } catch (const CalculatorClient::Errors::ClientError& error) {
    std::cerr << "client error: " << error.what() << '\n';
    return 2;
  } catch (const CalculatorProtocol::Errors::ProtocolError& error) {
    std::cerr << "protocol error: " << error.what() << '\n';
    return 3;
  } catch (const std::exception& error) {
    std::cerr << "unexpected error: " << error.what() << '\n';
    return 10;
  }
}
