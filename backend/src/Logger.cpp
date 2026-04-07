#include "Logger.h"
#include <filesystem>

std::unique_ptr<Logger> Logger::instance = nullptr;
std::mutex Logger::instanceMutex;

Logger::Logger() 
    : minLevel(LogLevel::INFO), consoleOutput(true), fileOutput(true) {}

Logger::~Logger() {
    shutdown();
}

Logger& Logger::getInstance() {
    std::lock_guard<std::mutex> lock(instanceMutex);
    if (!instance) {
        instance.reset(new Logger());
    }
    return *instance;
}

void Logger::init(const std::string& logPath, LogLevel level, bool console, bool file) {
    std::lock_guard<std::mutex> lock(logMutex);
    
    minLevel = level;
    consoleOutput = console;
    fileOutput = file;
    logFilePath = logPath;
    
    if (fileOutput) {
        // 创建日志目录
        std::filesystem::path path(logPath);
        if (path.has_parent_path()) {
            std::filesystem::create_directories(path.parent_path());
        }
        
        // 打开日志文件（追加模式）
        logFile.open(logPath, std::ios::app);
        if (!logFile.is_open()) {
            std::cerr << "[Logger] Failed to open log file: " << logPath << std::endl;
            fileOutput = false;
        }
    }
    
    info("Logger", "日志系统初始化完成 - 级别: " + getLevelString(level) + 
         ", 文件: " + logPath);
}

void Logger::shutdown() {
    std::lock_guard<std::mutex> lock(logMutex);
    if (logFile.is_open()) {
        logFile.close();
    }
}

void Logger::setLevel(LogLevel level) {
    std::lock_guard<std::mutex> lock(logMutex);
    minLevel = level;
}

std::string Logger::getLevelString(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO:  return "INFO ";
        case LogLevel::WARN:  return "WARN ";
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::FATAL: return "FATAL";
        default: return "UNKNOWN";
    }
}

std::string Logger::getTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S")
        << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

std::string Logger::formatMessage(LogLevel level, const std::string& module,
                                   const std::string& message) const {
    std::ostringstream oss;
    oss << "[" << getTimestamp() << "] "
        << "[" << getLevelString(level) << "] "
        << "[" << module << "] "
        << message;
    return oss.str();
}

void Logger::log(LogLevel level, const std::string& module, const std::string& message) {
    if (level < minLevel) return;
    
    std::lock_guard<std::mutex> lock(logMutex);
    
    std::string formattedMsg = formatMessage(level, module, message);
    
    if (consoleOutput) {
        // 根据级别使用不同颜色（仅Unix终端）
        #ifndef _WIN32
        switch (level) {
            case LogLevel::DEBUG: std::cout << "\033[36m"; break;  // Cyan
            case LogLevel::INFO:  std::cout << "\033[32m"; break;  // Green
            case LogLevel::WARN:  std::cout << "\033[33m"; break;  // Yellow
            case LogLevel::ERROR: std::cout << "\033[31m"; break;  // Red
            case LogLevel::FATAL: std::cout << "\033[35m"; break;  // Magenta
            default: break;
        }
        #endif
        
        std::cout << formattedMsg;
        
        #ifndef _WIN32
        std::cout << "\033[0m";  // Reset color
        #endif
        
        std::cout << std::endl;
    }
    
    if (fileOutput && logFile.is_open()) {
        logFile << formattedMsg << std::endl;
        logFile.flush();
    }
}

void Logger::debug(const std::string& module, const std::string& message) {
    log(LogLevel::DEBUG, module, message);
}

void Logger::info(const std::string& module, const std::string& message) {
    log(LogLevel::INFO, module, message);
}

void Logger::warn(const std::string& module, const std::string& message) {
    log(LogLevel::WARN, module, message);
}

void Logger::error(const std::string& module, const std::string& message) {
    log(LogLevel::ERROR, module, message);
}

void Logger::fatal(const std::string& module, const std::string& message) {
    log(LogLevel::FATAL, module, message);
}
