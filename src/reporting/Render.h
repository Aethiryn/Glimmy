#pragma once
#include <map>
#include <string>
#include "reporting/Colors.h"

namespace glimmy {

using Vars = std::map<std::string, std::string>;

inline Vars paletteVars(const Palette& palette) {
    return {{"red", palette.Red}, {"bright_red", palette.BrightRed}, {"green", palette.Green},
            {"yellow", palette.Yellow}, {"cyan", palette.Cyan}, {"magenta", palette.Magenta},
            {"gray", palette.Gray}, {"bold", palette.Bold}, {"reset", palette.Reset}};
}


inline std::string render(const std::string& templateString, const Vars& vars) {
    std::string out;
    out.reserve(templateString.size() * 2);
    size_t i = 0;

    while (i < templateString.size()) {
        if (templateString.compare(i, 2, "{{") == 0) {
            size_t end = templateString.find("}}", i + 2);

            if (end != std::string::npos) {
                auto it = vars.find(templateString.substr(i + 2, end - i - 2));

                if (it != vars.end()) {
                    out += it->second;
                    i = end + 2;

                    continue;
                }
            }
        }

        out += templateString[i++];
    }
    
    return out;
}

}  // namespace glimmy
