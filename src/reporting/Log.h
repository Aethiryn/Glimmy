#pragma once

#include <iosfwd>
#include <string>

#include "diagnostics/GlimmyError.h"

namespace glimmy {

void error(const GlimmyError& exception, std::ostream& output, const std::string& outputDirectory = ".");
void error(const GlimmyError& exception, const std::string& outputDirectory = ".");

}  // namespace glimmy
