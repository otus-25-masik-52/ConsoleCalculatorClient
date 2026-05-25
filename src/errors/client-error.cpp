#include "calculator-client/errors/client-error.h"

namespace CalculatorClient::Errors {

ClientError::ClientError(const CalculatorProtocol::Codes::StatusCode status_code, const std::string& message)
    : std::runtime_error(message), status_code_(status_code) {}

CalculatorProtocol::Codes::StatusCode ClientError::status_code() const noexcept {
  return status_code_;
}

}  // namespace CalculatorClient::Errors
