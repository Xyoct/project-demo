// config.cpp
#include "../include/config.h"
#include "../include/util.h"

#include <filesystem>
#include <fstream>

#include "../include/log.h"
#include "../include/toml.h"
Config& Config::get()
{
    static Config instance;
    return instance;
}

bool Config::init()
{
    Log& log = Log::get();
    std::filesystem::path exePath = utils::getExeDirectory().value_or(std::filesystem::current_path());
    std::filesystem::path configPath = exePath / ".." / "config" / "log_config.toml";
    if (!std::filesystem::exists(configPath)) {
        log.error("Not found config file!");
        return false;
    }

    std::ifstream file(configPath);
    if (!file.is_open()) {
        log.error("Open config file fail!");
        return false;
    }
    try {
        // 加载并解析 TOML 文件
        auto config = toml::parse_file(configPath.string());
        // 2. 获取 [logger] 表
        auto logger = config["logger"];
        if (!logger) {
            log.error("Missing [logger] table in config!");
            return false;
        };
       std::filesystem::path filePath = exePath /logger["log_file_path"].value_or(".log.txt");
        log.setLogFilePath(filePath);
        bool enableFileOutput = logger["enable_file_output"].value_or(true);
        log.setLogEnableFileOutput(enableFileOutput);
        int logLevel = logger["log_level"].value_or(0);
        log.setLogLevel(static_cast<Log::LogLevel>(logLevel));
        inited = true;
        return true;
    } catch (...) {
        log.error("Get config value fail!");
        return false;
    }
}
