#include "calculator-client/tcp/tcp-json-client.h"

#include <boost/asio.hpp>
#include <utility>

#include "calculator-client/errors/client-error.h"
#include "calculator-protocol/codes/status-code.h"

namespace CalculatorClient::Tcp {

using CalculatorProtocol::Codes::StatusCode;
using Errors::ClientError;

const std::string& TcpJsonClientConfig::host() const noexcept {
  return host_;
}

const std::string& TcpJsonClientConfig::port() const noexcept {
  return port_;
}

std::chrono::milliseconds TcpJsonClientConfig::timeout() const noexcept {
  return timeout_;
}

std::size_t TcpJsonClientConfig::max_response_size() const noexcept {
  return max_response_size_;
}

void TcpJsonClientConfig::set_host(std::string value) {
  host_ = std::move(value);
}

void TcpJsonClientConfig::set_port(std::string value) {
  port_ = std::move(value);
}

void TcpJsonClientConfig::set_timeout(const std::chrono::milliseconds value) noexcept {
  timeout_ = value;
}

void TcpJsonClientConfig::set_max_response_size(const std::size_t value) noexcept {
  max_response_size_ = value;
}

TcpJsonClient::TcpJsonClient(TcpJsonClientConfig config) : config_(std::move(config)) {}

std::string TcpJsonClient::exchange(const std::string_view request_json) const {
  boost::asio::ip::tcp::iostream stream;
  stream.expires_after(config_.timeout());
  stream.connect(config_.host(), config_.port());

  if (!stream) {
    throw ClientError{StatusCode::CLIENT_CONNECTION_FAILED, "failed to connect to " + config_.host() + ":" +
                                                                config_.port() + ": " + stream.error().message()};
  }

  stream << request_json << '\n' << std::flush;

  if (!stream) {
    throw ClientError{StatusCode::CLIENT_CONNECTION_FAILED, "failed to send request: " + stream.error().message()};
  }

  std::string response;
  std::getline(stream, response);

  if (!stream && response.empty()) {
    const auto error = stream.error();
    if (error == boost::asio::error::operation_aborted || error == boost::asio::error::timed_out) {
      throw ClientError{StatusCode::CLIENT_TIMEOUT, "request timed out"};
    }
    throw ClientError{StatusCode::CLIENT_CONNECTION_FAILED, "failed to read response: " + error.message()};
  }

  if (response.size() > config_.max_response_size()) {
    throw ClientError{StatusCode::MESSAGE_TOO_LARGE, "response is larger than allowed limit"};
  }

  return response;
}

}  // namespace CalculatorClient::Tcp
