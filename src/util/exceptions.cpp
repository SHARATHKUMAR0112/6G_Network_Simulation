#include "thz/exceptions.h"
#include <sstream>

namespace thz {
namespace util {

THzException::THzException(const std::string& message)
    : std::runtime_error(message) {
}

ConfigurationError::ConfigurationError(const std::string& paramName, const std::string& message)
    : THzException("Configuration error for parameter '" + paramName + "': " + message),
      paramName_(paramName) {
}

SimulationError::SimulationError(const std::string& message)
    : THzException("Simulation error: " + message) {
}

IOError::IOError(const std::string& filepath, const std::string& reason)
    : THzException("I/O error for file '" + filepath + "': " + reason),
      filepath_(filepath) {
}

ParseError::ParseError(const std::string& filepath, int lineNumber, const std::string& reason)
    : THzException([&]() {
        std::ostringstream oss;
        oss << "Parse error in file '" << filepath << "' at line " << lineNumber << ": " << reason;
        return oss.str();
    }()),
      filepath_(filepath),
      lineNumber_(lineNumber) {
}

} // namespace util
} // namespace thz
