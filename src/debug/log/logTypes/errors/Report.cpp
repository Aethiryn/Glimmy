#include <algorithm>
#include <iostream>
#include <bit>

#include "Report.h"
#include "../../tools/Banners.h"
#include "../../tools/Templates.h"
#include "../../tools/graphics/Render.h"


namespace {

// simulateur de cancer
size_t displayWidth(const std::string& string, size_t bytes) {
    size_t width = 0;

    for (size_t i = 0; i < std::min(bytes, string.size()); i++)
        if ((static_cast<unsigned char>(string[i]) & 0xC0) != 0x80) width++;
    
    return width;
}


size_t utf8Len(unsigned char character) {
    return character >= 0xF0  ?
        4 : character >= 0xE0 ?
        3 : character >= 0xC0 ?
        2 : 1;
}


std::string colorizeBanner(const std::string& art, const Palette& palette) {
    std::string out, current;

    // youpi! une lambda!
    auto style = [&](const std::string& string) {
        if (string != current) {
            out += palette.Reset + string;
            current = string;
        }
    };

    for (size_t i = 0; i < art.size();) {
        unsigned char character = static_cast<unsigned char>(art[i]);
        if (character == ' ' || character == '\n') {
            out += art[i++];
            continue;
        }

        size_t len = std::min(utf8Len(character), art.size() - i);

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

            std::cerr << std::hex << mask << ' ' << std::popcount(mask) << '\n';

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


std::string renderError(const Diagnostic& diagnostic, int index, const Palette& palette) {
    const std::string num = std::to_string(diagnostic.row);
    const std::string pad(num.size(), ' ');


    std::string src = diagnostic.sourceLine;
    std::replace(src.begin(), src.end(), '\t', ' ');

    
    while (!src.empty() && (src.back() == '\r' || src.back() == ' ')) src.pop_back();

    size_t byteCol = std::min(static_cast<size_t>(std::max(diagnostic.column - 1, 0)), src.size());

    
    size_t underline = diagnostic.length > 0
        ? static_cast<size_t>(diagnostic.length)
        : displayWidth(src.substr(byteCol), src.size() - byteCol);
    underline = std::max<size_t>(underline, 1);

    std::string caret(displayWidth(src, byteCol), ' ');
    caret += '^';
    caret.append(underline - 1, '~');


    std::vector<std::string> locs;
    size_t width = 0;

    for (const auto& frame : diagnostic.trace) {
        locs.push_back(frame.file + " [" + std::to_string(frame.row) + ":" + std::to_string(frame.column) + "]");
        width = std::max(width, displayWidth(locs.back(), locs.back().size()));
    }

    std::string trace;
    for (size_t i = 0; i < diagnostic.trace.size(); i++) {
        if (i) trace += "\n";

        size_t gap = width - displayWidth(locs[i], locs[i].size()) + 2;

        trace += pad + " " + palette.Gray + "│" + palette.Reset + "   " +
                palette.Cyan + ">" + palette.Reset + " " + locs[i] + std::string(gap, ' ') +
                palette.Gray + "→" + palette.Reset + "  " + diagnostic.trace[i].context;
    }


    if (trace.empty()) trace = pad + " " + palette.Gray + "│" + palette.Reset + "   (no trace)";


    Vars v = paletteVars(palette);

    v["index"]     = std::to_string(index);
    v["file"]      = diagnostic.file;
    v["line"]      = num;
    v["column"]    = std::to_string(diagnostic.column);
    v["pad"]       = pad;
    v["title"]     = diagnostic.title;
    v["source"]    = src;
    v["caret"]     = caret;
    v["message"]   = diagnostic.message;
    v["trace"]     = trace;
    v["hint_line"] = diagnostic.hint.empty() ? "" : palette.Green + "✦" + palette.Reset + " " + diagnostic.hint;

    return render(errorTemplate, v);
}

} // namespace



std::string renderReport(
    const std::vector<Diagnostic>& errors,
    const std::string& outputDirectory,
    const Palette& palette,
    bool withBanner
) {
    std::string out;
    if (withBanner) out += colorizeBanner(errorBannerArt, palette) + "\n";

    const size_t errorAmount = errors.size();
    out += "\n  " +
    palette.Bold + palette.Red + "✖ " +
    std::to_string(errorAmount) + (errorAmount == 1 ? " error" : " errors") + " recorded" +
    palette.Reset + "  " +
    palette.Gray + "→" +
    palette.Reset + "  " + palette.Cyan + outputDirectory +
    palette.Reset + "\n";

    int i = 1;
    for (const auto& diagnostic : errors) out += "\n" + renderError(diagnostic, i++, palette);
    return out;
}