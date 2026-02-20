#ifndef THZ_EXCEPTIONS_H
#define THZ_EXCEPTIONS_H

#include <stdexcept>
#include <string>

namespace thz {
namespace util {

/**
 * @brief Base exception class for all THz simulation errors
 */
class THzException : public std::runtime_error {
public:
    explicit THzException(const std::string& message);
    virtual ~THzException() = default;
};

/**
 * @brief Exception thrown when configuration validation fails
 */
class ConfigurationError : public THzException {
public:
    ConfigurationError(const std::string& paramName, const std::string& message);
    
    const std::string& getParameterName() const { return paramName_; }
    
private:
    std::string paramName_;
};

/**
 * @brief Exception thrown when simulation execution fails
 */
class SimulationError : public THzException {
public:
    explicit SimulationError(const std::string& message);
};

/**
 * @brief Exception thrown when file I/O operations fail
 */
class IOError : public THzException {
public:
    IOError(const std::string& filepath, const std::string& reason);
    
    const std::string& getFilePath() const { return filepath_; }
    
private:
    std::string filepath_;
};

/**
 * @brief Exception thrown when parsing fails
 */
class ParseError : public THzException {
public:
    ParseError(const std::string& filepath, int lineNumber, const std::string& reason);
    
    const std::string& getFilePath() const { return filepath_; }
    int getLineNumber() const { return lineNumber_; }
    
private:
    std::string filepath_;
    int lineNumber_;
};

} // namespace util
} // namespace thz

#endif // THZ_EXCEPTIONS_H
