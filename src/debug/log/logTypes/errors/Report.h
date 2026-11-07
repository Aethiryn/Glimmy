#pragma once
#include <string>
#include <vector>

#include "../../tools/graphics/Colors.h"
#include "Diagnostic.h"

std::string renderReport(
    const std::vector<Diagnostic>& errors,
    const std::string& outputDirectory,
    const Palette& palette,
    bool withBanner = true
);