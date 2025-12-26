cmake_minimum_required(VERSION 3.22)
project(cpp_coroutine_learn)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Conan integration
include(${CMAKE_BINARY_DIR}/conan_toolchain.cmake OPTIONAL)


# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Find Conan packages
find_package(benchmark REQUIRED)
find_package(GTest REQUIRED)
find_package(asio REQUIRED)

# Define source files
set(SOURCES
    src/main.cc
)


# Define the main executable
add_executable(${PROJECT_NAME} ${SOURCES})

# chapter01
add_executable(chapter01_simple_case src/chapter01/simple_case.cc)
add_executable(chapter01_resume_case src/chapter01/resume_case.cc)
add_executable(chapter01_use_case src/chapter01/use_case.cc)
add_executable(chapter01_co_yield_case src/chapter01/co_yield_case.cc)
add_executable(chapter01_co_await_case src/chapter01/co_await_case.cc)

target_link_libraries(chapter01_co_await_case PRIVATE asio::asio)


# Link libraries to the executable
if(TARGET benchmark::benchmark)
    target_link_libraries(${PROJECT_NAME} PRIVATE benchmark::benchmark)
endif()

if(TARGET GTest::GTest)
    target_link_libraries(${PROJECT_NAME} PRIVATE GTest::GTest GTest::Main)
endif()



# Set include directories
target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Platform-specific configurations
if(WIN32)
    # Windows-specific settings
    target_compile_definitions(${PROJECT_NAME} PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
    if(MSVC)
        target_compile_options(${PROJECT_NAME} PRIVATE /W4)
    endif()
elseif(UNIX)
    # Unix-like systems (Linux, macOS)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
        
        # Platform-specific definitions
        if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
            target_compile_definitions(${PROJECT_NAME} PRIVATE LINUX_PLATFORM)
        elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
            target_compile_definitions(${PROJECT_NAME} PRIVATE APPLE_PLATFORM)
        endif()
    endif()
endif()

# Create an install target
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

# Enable testing if GTest is available
enable_testing()
add_subdirectory(tests)

# Add benchmarks if in development mode
option(BUILD_BENCHMARKS "Build benchmark executables" ON)
if(BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()

