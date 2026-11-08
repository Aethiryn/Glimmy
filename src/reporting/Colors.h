#pragma once
#include <cstdio>
#include <cstdlib>
#include <string>

#ifdef _WIN32
  #include <io.h>
  #define GLM_ISATTY(file) _isatty(_fileno(file))
#else
  #include <unistd.h>
  #define GLM_ISATTY(file) isatty(fileno(file))
#endif

namespace glimmy {

struct Palette {
    std::string Red, BrightRed, Green, Yellow, Cyan, Magenta, Gray, Bold, Reset;

    static Palette on() {
        // bonsoir je suis une des rares utilisations d'ia :D
        return {"\033[38;5;196m", "\033[38;5;203m", "\033[32m", "\033[33m", "\033[36m",
                "\033[35m", "\033[90m", "\033[1m",  "\033[0m"};
    }
    static Palette off() { return { }; } 
};


inline bool colorsWanted(FILE* file) {
    return std::getenv("NO_COLOR") == nullptr && GLM_ISATTY(file);
}

}  // namespace glimmy
