#pragma once

#include <iosfwd>
#include <string>

#include "logTypes/errors/GlimmyError.h"

void error(const GlimmyError& exception, std::ostream& output, const std::string& outputDirectory = ".");
void error(const GlimmyError& exception, const std::string& outputDirectory = ".");