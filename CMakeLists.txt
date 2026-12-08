cmake_minimum_required(VERSION 3.23)

project(AutomaticDifferentiation)

add_executable(autodiff
  main.cpp
  lexer.h
  lexer.cpp
)

target_include_directories(autodiff
  PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}"
)
