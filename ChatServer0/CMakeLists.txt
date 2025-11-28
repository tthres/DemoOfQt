cmake_minimum_required(VERSION 3.10)
project(chat_server)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 设置编译选项（Linux下）
if (CMAKE_SYSTEM_NAME MATCHES "Linux")
    # 开启警告、优化等级O2、支持POSIX标准
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2 -D_POSIX_C_SOURCE=200809L")
    # 链接线程库（filesystem可能需要）
    link_libraries(pthread)
endif()

# 查找源文件
file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB_RECURSE HEADERS "src/*.h")

# 添加可执行文件
add_executable(chat_server ${SOURCES} ${HEADERS})

# 设置输出目录（可选）
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_BINARY_DIR}/bin)

# 包含头文件目录
target_include_directories(chat_server PRIVATE ${PROJECT_SOURCE_DIR}/src)