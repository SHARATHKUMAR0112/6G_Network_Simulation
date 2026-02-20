#include "thz/logger.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <ctime>
#include <filesystem>

namespace thz {
namespace util {

Logger::Logger()
    : maxFileSizeBytes_(10 * 1024 * 1024),  // 10 MB default
      verboseMode_(false),
      minLogLevel_(LogLevel::INFO),
      initialized_(false) {
}

Logger::~Logger() {
    close();
}

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

void Logger::initialize(const std::string& logFilePath, 
                       size_t maxFileSizeBytes,
                       bool verboseMode) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    // Close existing file if open
    if (logFile_.is_open()) {
        logFile_.close();
    }
    
    logFilePath_ = logFilePath;
    maxFileSizeBytes_ = maxFileSizeBytes;
    verboseMode_ = verboseMode;
    
    // Open log file in append mode
    logFile_.open(logFilePath_, std::ios::app);
    if (!logFile_.is_open()) {
        std::cerr << "Failed to open log file: " << logFilePath_ << std::endl;
        return;
    }
    
    initialized_ = true;
    
    // Log initialization message directly without calling log() to avoid recursion
    std::ostringstream oss;
    oss << getCurrentTimestamp() << " "
        << "[INFO] "
        << "[Logger] "
        << "Logger initialized: " << logFilePath_;
    
    logFile_ << oss.str() << std::endl;
    logFile_.flush();
}

void Logger::setLogLevel(LogLevel level) {
    std::lock_guard<std::mutex> lock(mutex_);
    minLogLevel_ = level;
}

void Logger::setVerboseMode(bool enabled) {
    std::lock_guard<std::mutex> lock(mutex_);
    verboseMode_ = enabled;
}

void Logger::debug(const std::string& component, const std::string& message) {
    log(LogLevel::DEBUG, component, message);
}

void Logger::info(const std::string& component, const std::string& message) {
    log(LogLevel::INFO, component, message);
}

void Logger::warning(const std::string& component, const std::string& message) {
    log(LogLevel::WARNING, component, message);
}

void Logger::error(const std::string& component, const std::string& message) {
    log(LogLevel::ERROR, component, message);
}

void Logger::flush() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (logFile_.is_open()) {
        logFile_.flush();
    }
}

void Logger::close() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (logFile_.is_open()) {
        // Log closing message directly without calling log() to avoid issues
        std::ostringstream oss;
        oss << getCurrentTimestamp() << " "
            << "[INFO] "
            << "[Logger] "
            << "Logger closing";
        
        logFile_ << oss.str() << std::endl;
        logFile_.close();
    }
    initialized_ = false;
}

void Logger::log(LogLevel level, const std::string& component, const std::string& message) {
    // Check if level is enabled
    if (level < minLogLevel_) {
        return;
    }
    
    std::lock_guard<std::mutex> lock(mutex_);
    
    // Check if rotation is needed
    if (initialized_ && getFileSize() >= maxFileSizeBytes_) {
        rotateLogFile();
    }
    
    // Format log entry
    std::ostringstream oss;
    oss << getCurrentTimestamp() << " "
        << "[" << logLevelToString(level) << "] "
        << "[" << component << "] "
        << message;
    
    std::string logEntry = oss.str();
    
    // Write to file
    if (initialized_ && logFile_.is_open()) {
        logFile_ << logEntry << std::endl;
        logFile_.flush();
    }
    
    // Write to console if verbose mode
    if (verboseMode_) {
        if (level == LogLevel::ERROR) {
            std::cerr << logEntry << std::endl;
        } else {
            std::cout << logEntry << std::endl;
        }
    }
}

void Logger::rotateLogFile() {
    if (!logFile_.is_open()) {
        return;
    }
    
    // Close current file
    logFile_.close();
    
    // Rename current log file with timestamp
    std::string timestamp = getCurrentTimestamp();
    // Replace spaces and colons with underscores for filename
    for (char& c : timestamp) {
        if (c == ' ' || c == ':') {
            c = '_';
        }
    }
    
    std::string rotatedPath = logFilePath_ + "." + timestamp;
    
    try {
        std::filesystem::rename(logFilePath_, rotatedPath);
    } catch (const std::exception& e) {
        std::cerr << "Failed to rotate log file: " << e.what() << std::endl;
    }
    
    // Open new log file
    logFile_.open(logFilePath_, std::ios::app);
    if (!logFile_.is_open()) {
        std::cerr << "Failed to reopen log file after rotation: " << logFilePath_ << std::endl;
    }
}

std::string Logger::getCurrentTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    oss << "." << std::setfill('0') << std::setw(3) << ms.count();
    
    return oss.str();
}

std::string Logger::logLevelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR:   return "ERROR";
        default:                return "UNKNOWN";
    }
}

size_t Logger::getFileSize() const {
    if (!logFile_.is_open()) {
        return 0;
    }
    
    try {
        return std::filesystem::file_size(logFilePath_);
    } catch (const std::exception&) {
        return 0;
    }
}

} // namespace util
} // namespace thz
