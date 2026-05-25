#pragma once

#include <chrono>
#include <cstddef>
#include <string>
#include <string_view>

namespace CalculatorClient::Tcp {

class TcpJsonClientConfig {
 public:
  [[nodiscard]] const std::string& host() const noexcept;
  [[nodiscard]] const std::string& port() const noexcept;
  [[nodiscard]] std::chrono::milliseconds timeout() const noexcept;
  [[nodiscard]] std::size_t max_response_size() const noexcept;

  void set_host(std::string value);
  void set_port(std::string value);
  void set_timeout(std::chrono::milliseconds value) noexcept;
  void set_max_response_size(std::size_t value) noexcept;

 private:
  std::string host_{"127.0.0.1"};
  std::string port_{"5555"};
  std::chrono::milliseconds timeout_{5000};
  std::size_t max_response_size_{64 * 1024};
};

class TcpJsonClient {
 public:
  explicit TcpJsonClient(TcpJsonClientConfig config);

  [[nodiscard]] std::string exchange(std::string_view request_json) const;

 private:
  TcpJsonClientConfig config_;
};

}  // namespace CalculatorClient::Tcp
