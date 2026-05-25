#pragma once

#include <chrono>
#include <optional>
#include <string>
#include <vector>

namespace CalculatorClient::Cli {

class CommandLineOptions {
 public:
  [[nodiscard]] const std::string& host() const noexcept;
  [[nodiscard]] const std::string& port() const noexcept;
  [[nodiscard]] const std::string& operation() const noexcept;
  [[nodiscard]] const std::vector<std::int64_t>& operands() const noexcept;
  [[nodiscard]] const std::optional<std::string>& raw_json() const noexcept;
  [[nodiscard]] const std::optional<std::string>& request_id() const noexcept;
  [[nodiscard]] std::chrono::milliseconds timeout() const noexcept;
  [[nodiscard]] bool debug_enabled() const noexcept;
  [[nodiscard]] bool help_requested() const noexcept;

  void set_host(std::string value);
  void set_port(std::string value);
  void set_operation(std::string value);
  void set_operands(std::vector<std::int64_t> value);
  void set_raw_json(std::optional<std::string> value);
  void set_request_id(std::optional<std::string> value);
  void set_timeout(std::chrono::milliseconds value) noexcept;
  void set_debug_enabled(bool value) noexcept;
  void set_help_requested(bool value) noexcept;

 private:
  std::string host_{"127.0.0.1"};
  std::string port_{"5555"};
  std::string operation_;
  std::vector<std::int64_t> operands_;
  std::optional<std::string> raw_json_;
  std::optional<std::string> request_id_;
  std::chrono::milliseconds timeout_{5000};
  bool debug_enabled_{false};
  bool help_requested_{false};
};

}  // namespace CalculatorClient::Cli
