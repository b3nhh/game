cmake_minimum_required(VERSION 3.10.0)
project(project32 VERSION 0.1.0 LANGUAGES C CXX)


find_package(raylib REQUIRED)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE include)

#link raylib libary
target_link_libraries(${PROJECT_NAME} raylib)

