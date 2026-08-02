#pragma once

#include <filesystem>
#include <optional>

namespace utils {
    // 获取当前可执行文件所在的父目录路径
    // 成功返回 std::optional 包含的路径，失败返回 std::nullopt
    [[nodiscard]] std::optional<std::filesystem::path> getExeDirectory();
} // namespace utils
