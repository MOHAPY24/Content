# CmakeLists.txt

cmake_minimum_required(VERSION 3.10)
project(Content)
set(CMAKE_C_STANDARD 17)
add_executable(Content src/main.c src/tokenize.c src/parser.c src/executor.c)
