
cmake_minimum_required(VERSION 3.20)

project(NetScope
    VERSION 1.0.0
    DESCRIPTION "C++ Network Diagnostics Platform"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(netscope
    src/main.cpp
    src/dns_resolver.cpp
    src/tcp_checker.cpp
    src/monitor.cpp
    src/diagnosis.cpp    
)

target_include_directories(netscope PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

if(WIN32)
    target_link_libraries(netscope PRIVATE ws2_32)
endif()

if(MSVC)
    target_compile_options(netscope PRIVATE /W4)
else()
    target_compile_options(netscope PRIVATE -Wall -Wextra -Wpedantic)
endif()
