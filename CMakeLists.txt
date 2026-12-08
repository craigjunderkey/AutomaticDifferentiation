cmake_minimum_required(VERSION 3.23)
project(AutomaticDifferentiation)

file(GLOB_RECURSE SOURCES
    src/*.h
    src/*.c*
)

add_executable(${PROJECT_NAME} ${SOURCES})
