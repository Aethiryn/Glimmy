#pragma once
#include <string>
#include <vector>

struct Frame {
    std::string file;
    std::string context;

    int row = 1, column = 1;
};

struct Diagnostic {
    std::string title;
    std::string message;
    std::string hint;
    std::string file;
    std::string sourceLine;

    std::vector<Frame> trace;

    int row = 1, column = 1, length = 1;
};