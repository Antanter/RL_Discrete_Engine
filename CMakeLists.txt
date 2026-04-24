cmake_minimum_required(VERSION 3.20)
project(environ VERSION 0.1.0 LANGUAGES CXX)

# ----- Global compile settings -----
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ----- Compiler warnings -----
add_library(project_warnings INTERFACE)
target_compile_options(project_warnings INTERFACE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

# ----- Core library -----
add_library(${PROJECT_NAME}_core
    src/core/ParserCLI.cpp
    src/core/ParserCSV.cpp
    src/core/Exception.cpp
    src/example/Run.cpp
    src/example/SportsBettingEnv.cpp
    src/example/RandomAgent.cpp
    src/example/MarketAgent.cpp
)

target_include_directories(${PROJECT_NAME}_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME}_core PUBLIC project_warnings)

# ----- Executable -----
add_executable(${PROJECT_NAME} app/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}_core)
