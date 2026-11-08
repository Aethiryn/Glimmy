#include "Report.h"

#include <algorithm>

#include "common/Utf8.h"
#include "reporting/Banner.h"
#include "reporting/Banners.h"
#include "reporting/Render.h"
#include "reporting/Templates.h"

namespace glimmy {

namespace {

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

}  // namespace glimmy
