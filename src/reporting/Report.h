#pragma once
#include <string>
#include <vector>

#include "reporting/Colors.h"
#include "diagnostics/Diagnostic.h"

namespace glimmy {

std::string renderReport(
    const std::vector<Diagnostic>& errors,
    const std::string& outputDirectory,
    const Palette& palette,
    bool withBanner = true
);

}  // namespace glimmy
