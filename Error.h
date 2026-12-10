//
// Created by kunal on 07/12/26.
//

#ifndef JLOX_ERROR_H
#define JLOX_ERROR_H



#include <iostream>
#include <string_view>

inline bool hadError = false;

static void report(int line, std::string_view where,
                   std::string_view message) {
    std::cerr <<
        "[line " << line << "] Error" << where << ": " << message <<
        "\n";
    hadError = true;
}

void error(int line, std::string_view message) {
    report(line, "", message);
}

#endif //JLOX_ERROR_H
