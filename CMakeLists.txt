cmake_minimum_required(VERSION 3.20)
project(mm-ext-voice2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTING "Build standalone unit tests" ON)

add_library(voice_core STATIC
    src/config.cpp
    src/ringbuffer.cpp
    src/tcp_server.cpp
)
set_target_properties(voice_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(voice_core PUBLIC src)
if(WIN32)
    target_link_libraries(voice_core PUBLIC ws2_32)
endif()

add_library(voice2 SHARED
    src/plugin.cpp
)
set_target_properties(voice2 PROPERTIES PREFIX "")
target_link_libraries(voice2 PRIVATE voice_core)

if(BUILD_TESTING)
    enable_testing()
    add_executable(test_ringbuffer tests/test_ringbuffer.cpp)
    target_link_libraries(test_ringbuffer PRIVATE voice_core)
    add_test(NAME test_ringbuffer COMMAND test_ringbuffer)

    add_executable(test_config tests/test_config.cpp)
    target_link_libraries(test_config PRIVATE voice_core)
    add_test(NAME test_config COMMAND test_config)
endif()
