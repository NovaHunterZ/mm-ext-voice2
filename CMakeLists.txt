cmake_minimum_required(VERSION 3.20)
project(mm-ext-voice2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTING "Build standalone unit tests" ON)
option(MM_EXT_VOICE2_WITH_METAMOD "Build against Metamod:Source and hl2sdk (cs2)" OFF)
set(MMSOURCE_ROOT "" CACHE PATH "Path to metamod-source")
set(HL2SDK_ROOT "" CACHE PATH "Path to hl2sdk (cs2)")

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

if(MM_EXT_VOICE2_WITH_METAMOD)
    if(NOT MMSOURCE_ROOT OR NOT HL2SDK_ROOT)
        message(FATAL_ERROR "MMSOURCE_ROOT and HL2SDK_ROOT must be set when MM_EXT_VOICE2_WITH_METAMOD=ON")
    endif()
    target_compile_definitions(voice2 PRIVATE
        MM_EXT_VOICE2_WITH_METAMOD
        META_IS_SOURCE2
        PLATFORM_64BITS
        SOURCE_ENGINE=24
        $<$<PLATFORM_ID:Windows>:WIN32 _WIN32 _WINDOWS COMPILER_MSVC>
        $<$<PLATFORM_ID:Linux>:POSIX LINUX _LINUX GNUC COMPILER_GCC stricmp=strcasecmp _stricmp=strcasecmp>
    )
    target_include_directories(voice2 PRIVATE
        "${MMSOURCE_ROOT}/core"
        "${MMSOURCE_ROOT}/core/sourcehook"
        "${MMSOURCE_ROOT}/third_party/khook/include"
        "${MMSOURCE_ROOT}/third_party/amtl"
        "${HL2SDK_ROOT}/public"
        "${HL2SDK_ROOT}/public/engine"
        "${HL2SDK_ROOT}/public/tier0"
        "${HL2SDK_ROOT}/public/tier1"
        "${HL2SDK_ROOT}/public/mathlib"
        "${HL2SDK_ROOT}/common"
        "${HL2SDK_ROOT}/thirdparty/protobuf-3.21.8/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/deps/proto_gen"
    )
    target_sources(voice2 PRIVATE
        "${HL2SDK_ROOT}/tier1/convar.cpp"
        "${HL2SDK_ROOT}/interfaces/interfaces.cpp"
    )
    if(WIN32)
        target_link_libraries(voice2 PRIVATE
            "${HL2SDK_ROOT}/lib/public/win64/tier0.lib"
            "${HL2SDK_ROOT}/lib/public/win64/interfaces.lib"
        )
    endif()
endif()

if(BUILD_TESTING)
    enable_testing()
    add_executable(test_ringbuffer tests/test_ringbuffer.cpp)
    target_link_libraries(test_ringbuffer PRIVATE voice_core)
    add_test(NAME test_ringbuffer COMMAND test_ringbuffer)

    add_executable(test_config tests/test_config.cpp)
    target_link_libraries(test_config PRIVATE voice_core)
    add_test(NAME test_config COMMAND test_config)
endif()
