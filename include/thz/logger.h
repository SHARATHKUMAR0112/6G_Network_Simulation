#ifndef THZ_LOGGER_H
#define THZ_LOGGER_H

#include <string>
#include <fstream>
#include <mutex>
#include <memory>
#include <sstream>

namespace thz {
namespace util {

/**
 * @brief Log level enumeration
 */
enum class LogLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR
};

/**
 * @brief Thread-safe logger with file rotation and console output
 */
class Logger {
public:
    /**
     * @brief Get the singleton logger instance
     */
    static Logger& getInstance();
    
    /**
     * @brief Initialize the logger with file path and settings
     * @param logFilePath Path to the log file
     * @param maxFileSizeBytes Maximum file size before rotation (default: 10 MB)
     * @param verboseMode Enable console output (default: false)
     */
    void initialize(const std::string& logFilePath, 
                   size_t maxFileSizeBytes = 10 * 1024 * 1024,
                   bool verboseMode = false);
    
    /**
     * @brief Set the minimum log level
     */
    void setLogLevel(LogLevel level);
    
    /**
     * @brief Enable or disable verbose mode (console output)
     */
    void setVerboseMode(bool enabled);
    
    /**
     * @brief Log a message at DEBUG level
     */
    void debug(const std::string& component, const std::string& message);
    
    /**
     * @brief Log a message at INFO level
     */
    void info(const std::string& component, const std::string& message);
    
    /**
     * @brief Log a message at WARNING level
     */
    void warning(const std::string& component, const std::string& message);
    
    /**
     * @brief Log a message at ERROR level
     */
    void error(const std::string& component, const std::string& message);
    
    /**
     * @brief Flush the log file
     */
    void flush();
    
    /**
     * @brief Close the log file
     */
    void close();
    
    // Delete copy constructor and assignment operator
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    
private:
    Logger();
    ~Logger();
    
    void log(LogLevel level, const std::string& component, const std::string& message);
    void rotateLogFile();
    std::string getCurrentTimestamp() const;
    std::string logLevelToString(LogLevel level) const;
    size_t getFileSize() const;
    
    std::string logFilePath_;
    size_t maxFileSizeBytes_;
    bool verboseMode_;
    LogLevel minLogLevel_;
    std::ofstream logFile_;
    std::mutex mutex_;
    bool initialized_;
};

} // namespace util
} // namespace thz

#endif // THZ_LOGGER_H
