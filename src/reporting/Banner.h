#pragma once
#include <string>

#include "reporting/Colors.h"

// Colore une bannière en braille : cellules denses = forme, clairsemées = bruit.
namespace glimmy {

std::string colorizeBanner(const std::string& art, const Palette& palette);

}  // namespace glimmy
