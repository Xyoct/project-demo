#include "../include/log.h"

#include <chrono>
#include <filesystem>
#include <format>
#include <iostream>

Log::Log() {};
Log::~Log()
{
    if (logFile.is_open()) {
        logFile.close();
    }
};
Log& Log::get()
{
    static Log instance;
    return instance;
};
// 设置日志过滤级别
void Log::setLogLevel(Log::LogLevel level) { logLevel = level; };

// 输出不同级别的日志
void Log::info(const std::string& msg)
{
    if (logLevel <= Log::LogLevel::INFO) {
        std::string _msg = std::format("[info] {} {}", getCurrentTime(), msg);
        writeLogToFile(_msg);
        std::cout << Color::BLUE << _msg << Color::RESET << std::endl;
    }
};
void Log::warn(const std::string& msg)
{
    if (logLevel <= Log::LogLevel::WARNING) {
        std::string _msg = std::format("[warn] {} {}", getCurrentTime(), msg);
        writeLogToFile(_msg);
        std::cout << Color::YELLOW << _msg << Color::RESET << std::endl;
    }
};
void Log::error(const std::string& msg)
{
    if (logLevel <= Log::LogLevel::ERROR) {
        std::string _msg = std::format("[error] {} {}", getCurrentTime(), msg);
        writeLogToFile(_msg);
        std::cerr << Color::RED << _msg << Color::RESET << std::endl;
    }
};

std::string Log::getCurrentTime()
{
    auto now = std::chrono::system_clock::now();
    auto beijing_time = now + std::chrono::hours(8);
    // 格式字符串 "{:%Y-%m-%d %H:%M:%S}" 表示：年-月-日 时:分:秒
    std::string time_str = std::format("{:%Y-%m-%d %H:%M:%S}", beijing_time);

    return time_str;
};
void Log::writeLogToFile(const std::string& msg)
{
    if (!enableFileOutput) {
        return;
    }
    std::filesystem::path logPath(logFilePath);
    std::filesystem::path parentDir = logPath.parent_path();

    // 如果父目录非空，则递归创建
    if (!parentDir.empty()) {
        std::error_code ec;
        if (!std::filesystem::create_directories(parentDir, ec)) {
            // 创建失败或目录已存在
            if (ec) {
                error("Failed to create log directory: " + parentDir.string() +
                          ", error: " + ec.message());
                return;
            }
            // 如果 ec 为 0，表示目录已存在或未做任何操作，正常继续
        }
    }
    if (!logFile.is_open()) {
        logFile.open(logFilePath, std::ios::app);
    }
    if (!logFile.is_open()) {
        std::cerr << Color::RED << "log file open fail!" << Color::RESET << std::endl;
    }
    std::lock_guard<std::mutex> lock(fileMutex);
    if (logFile.is_open()) {
        logFile << msg << std::endl;
    }
};

void Log::setLogFilePath(std::filesystem::path logFilePath) { this->logFilePath = logFilePath; }
void Log::setLogEnableFileOutput(bool enable) { this->enableFileOutput = enable; }
