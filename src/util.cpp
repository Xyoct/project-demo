#include "../include/util.h"
#include <filesystem>
#include <vector>
#include <string>
#ifdef _WIN32
#include <windows.h>
#else
#include <limits.h>
#include <unistd.h>
#endif
namespace utils {

    std::optional<std::filesystem::path> getExeDirectory() {
#ifdef _WIN32
        // ---------- Windows 实现 ----------
        std::vector<char> buffer(MAX_PATH);
        DWORD result = 0;

        while (true) {
            result = GetModuleFileNameA(nullptr, buffer.data(), 
                                        static_cast<DWORD>(buffer.size()));
            if (result == 0) {
                return std::nullopt; // 获取失败（如权限问题）
            }
            if (result < buffer.size()) {
                buffer.resize(result); // 截断到实际长度
                break;
            }
            // 缓冲区不够，翻倍重试（非常罕见的极端长路径）
            buffer.resize(buffer.size() * 2);
        }

        // 构造 path 并剥离出父目录
        return std::filesystem::path(std::string(buffer.data(), buffer.size()))
               .parent_path();

#else
        // ---------- Linux / macOS 实现 ----------
        std::vector<char> buffer(PATH_MAX);
        ssize_t result = 0;

        while (true) {
            result = readlink("/proc/self/exe", buffer.data(), buffer.size() - 1);
            if (result == -1) {
                return std::nullopt; // 读取失败
            }
            if (static_cast<size_t>(result) < buffer.size() - 1) {
                buffer[result] = '\0';
                break;
            }
            // 缓冲区不够，翻倍
            buffer.resize(buffer.size() * 2);
        }

        // 构造 path 并剥离出父目录
        return std::filesystem::path(buffer.data()).parent_path();
#endif
    }

}
