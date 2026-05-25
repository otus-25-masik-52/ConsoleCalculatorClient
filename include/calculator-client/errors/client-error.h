#pragma once

#include <stdexcept>
#include <string>

#include "calculator-protocol/codes/status-code.h"

namespace CalculatorClient::Errors {

class ClientError final : public std::runtime_error {
 public:
  ClientError(CalculatorProtocol::Codes::StatusCode status_code, const std::string& message);

  [[nodiscard]] CalculatorProtocol::Codes::StatusCode status_code() const noexcept;

 private:
  CalculatorProtocol::Codes::StatusCode status_code_;
};

}  // namespace CalculatorClient::Errors
