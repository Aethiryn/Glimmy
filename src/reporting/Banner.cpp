#include "Banner.h"

#include <algorithm>
#include <bit>

#include "common/Utf8.h"

namespace glimmy {

std::string colorizeBanner(const std::string& art, const Palette& palette) {
    std::string out, current;

    // youpi! une lambda!
    auto style = [&](const std::string& string) {
        if (string != current) {
            out += palette.Reset + string;
            current = string;
        }
    };

    for (std::size_t i = 0; i < art.size();) {
        unsigned char character = static_cast<unsigned char>(art[i]);
        if (character == ' ' || character == '\n') {
            out += art[i++];
            continue;
        }

        std::size_t len = std::min(utf8Len(character), art.size() - i);

        bool braille =
            (len == 3) &&
            (character == 0xE2) && 
            ((static_cast<unsigned char>(art[i + 1]) & 0xFC) == 0xA0);

        if (braille) {
            
            // pas fan de ca
            unsigned mask =
                ((static_cast<unsigned char>(art[i + 1]) - 0xA0) << 6) |
                (static_cast<unsigned char>(art[i + 2]) - 0x80);

            if (mask == 0) {
                out.append(art, i, len); i += len;
                continue;
            }

            style(std::popcount(mask) >= 4 ? palette.Red : palette.BrightRed);
        } else {
            style(palette.Bold + palette.Red);
        }

        out.append(art, i, len);
        i += len;
    }

    out += palette.Reset;

    return out;
}

}  // namespace glimmy
