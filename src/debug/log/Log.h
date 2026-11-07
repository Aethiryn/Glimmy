#pragma once

#include <string>

#include "logTypes/errors/GlimmyError.h"

void error(const GlimmyError& exception, const std::string& outputDirectory = ".");