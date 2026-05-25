#include "calculator-client/app/client-application.h"

#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <chrono>
#include <iostream>
#include <random>
#include <string>

#include "calculator-client/errors/client-error.h"
#include "calculator-client/tcp/tcp-json-client.h"
#include "calculator-protocol/codes/operation-code.h"
#include "calculator-protocol/codes/status-code.h"
#include "calculator-protocol/formats/json-codec.h"
#include "calculator-protocol/types/client-info.h"
#include "calculator-protocol/types/request-options.h"

namespace CalculatorClient::App {

using CalculatorProtocol::Codes::StatusCode;
using CalculatorProtocol::Formats::JsonCodec;
using CalculatorProtocol::Models::CalculationRequest;
using CalculatorProtocol::Models::CalculationResponse;

int ClientApplication::run(const Cli::CommandLineOptions& options) {
  Tcp::TcpJsonClientConfig config;
  config.set_host(options.host());
  config.set_port(options.port());
  config.set_timeout(options.timeout());

  const Tcp::TcpJsonClient client{std::move(config)};

  const auto request_json =
      options.raw_json().has_value() ? *options.raw_json() : JsonCodec::serialize_request(build_request(options));
  const auto response_json = client.exchange(request_json);
  const auto response = JsonCodec::parse_response(response_json);

  print_response(response);
  return response.status_code() == StatusCode::OK ? 0 : 1;
}

CalculationRequest ClientApplication::build_request(const Cli::CommandLineOptions& options) {
  CalculationRequest request;
  request.set_request_id(options.request_id().value_or(make_request_id()));

  const auto operation = CalculatorProtocol::Codes::operation_code_from_string(options.operation());
  if (!operation.has_value()) {
    throw Errors::ClientError{StatusCode::INVALID_OPERATION, "unknown operation: " + options.operation()};
  }

  request.set_operation(*operation);
  request.set_operands(options.operands());

  CalculatorProtocol::Types::ClientInfo client_info;
  client_info.set_name("console-calculator-client");
  client_info.set_version("1.0.0");
  client_info.set_transport("tcp-json");
  request.set_client_info(std::move(client_info));

  CalculatorProtocol::Types::RequestOptions request_options;
  request_options.set_timeout_ms(static_cast<std::uint32_t>(options.timeout().count()));
  request_options.set_debug_enabled(options.debug_enabled());
  request_options.set_include_timing(options.debug_enabled());
  request_options.set_include_result_source(options.debug_enabled());
  request.set_request_options(request_options);

  return request;
}

std::string ClientApplication::make_request_id() {
  thread_local boost::uuids::random_generator generator;
  return "req-" + boost::uuids::to_string(generator());
}

void ClientApplication::print_response(const CalculationResponse& response) {
  std::cout << "request_id: " << response.request_id() << '\n';
  std::cout << "status: " << CalculatorProtocol::Codes::to_string(response.status_code()) << " ("
            << CalculatorProtocol::Codes::to_numeric_code(response.status_code()) << ")\n";

  if (response.result_info().has_value()) {
    std::cout << "result: " << response.result_info()->value() << '\n';
  }

  if (response.error_info().has_value()) {
    std::cout << "error: " << response.error_info()->message() << '\n';
  }

  if (response.result_source().has_value()) {
    std::cout << "source: " << CalculatorProtocol::Types::to_string(*response.result_source()) << '\n';
  }

  if (response.timing_info().has_value()) {
    std::cout << "duration_ms: " << response.timing_info()->total_duration_ms() << '\n';
  }
}

}  // namespace CalculatorClient::App
