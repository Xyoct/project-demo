cmake_minimum_required(VERSION 3.10)
project(MyCppProject)

# ---------- 强制使用 GCC（MinGW）编译器 ----------
set(CMAKE_C_COMPILER gcc CACHE STRING "C compiler" FORCE)
set(CMAKE_CXX_COMPILER g++ CACHE STRING "C++ compiler" FORCE)

# ---------- 默认构建类型为 Debug ----------
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# ---------- C++ 标准 ----------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# 设置 exe 输出到 build/bin
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
# ---------- 调试与优化标志 ----------
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -O0")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g -O0")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O2")
endif()

# ---------- 生成 compile_commands.json ----------
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# ---------- 添加可执行文件 ----------
add_executable(try src/main.cpp)

# ---------- 头文件包含目录 ----------
# 方式一：全局包含（影响所有目标）
include_directories(include)

# 方式二：仅对当前目标生效（推荐）
# target_include_directories(try PRIVATE
#     include          # 项目内部的公共头文件目录
#     ${PROJECT_SOURCE_DIR}/src   # 如果头文件和源码混在一起，可添加
#     # 其他需要的路径，例如外部库路径
# )

# ---------- （可选）添加其他源文件 ----------
target_sources(try PRIVATE src/config.cpp src/util.cpp src/log.cpp)
# # 添加库
# find_library(LOG_LIB log PATHS lib/log REQUIRED)
# target_link_libraries(try ${LOG_LIB})
# 复制整个 config 文件夹到可执行文件所在的构建目录
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/config/ 
     DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/config)

set(CMAKE_INSTALL_PREFIX ${CMAKE_BINARY_DIR}/output)
install(TARGETS try RUNTIME DESTINATION .)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/config/ 
        DESTINATION config)
