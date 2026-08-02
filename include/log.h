#pragma once
#include <filesystem>
#include <fstream>
#include <string>
#include <mutex>

// 使用 constexpr 常量替代宏，放在命名空间内避免污染
namespace Color {
inline constexpr const char* RESET = "\033[0m";
inline constexpr const char* RED = "\033[31m";
inline constexpr const char* YELLOW = "\033[33m";
inline constexpr const char* BLUE = "\033[34m";
inline constexpr const char* BOLD = "\033[1m";
}  // namespace Color

class Log {
   public:
    // 日志级别（数值越大越严重）
    enum class LogLevel { INFO = 0, WARNING = 1, ERROR = 2 };
    Log(const Log&) = delete;
    Log& operator=(const Log&) = delete;
    static Log& get();

    // 设置日志过滤级别
    void setLogLevel(LogLevel level);
    void setLogFilePath(std::filesystem::path logFilePath);
    void setLogEnableFileOutput(bool enable);

    // 输出不同级别的日志
    void info(const std::string& msg);
    void warn(const std::string& msg);
    void error(const std::string& msg);

   private:
    // 构造函数（可带默认级别）
    Log();
    ~Log();
    std::filesystem::path logFilePath = "log.txt";
    bool enableFileOutput = false;
    void writeLogToFile(const std::string& msg);
    std::string getCurrentTime();
    LogLevel logLevel = LogLevel::INFO;  // 默认只显示错误
    std::fstream logFile;
    mutable std::mutex fileMutex;
};
