cmake_minimum_required(VERSION 4.3)
project(Jlox)

set(CMAKE_CXX_STANDARD 23)

add_executable(Jlox main.cpp
        TokenType.h
        Token.h
        Scanner.h
        Error.h)
