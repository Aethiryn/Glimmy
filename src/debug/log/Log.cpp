#include "Log.h"

#include <iostream>

#include "logTypes/errors/Report.h"

void error(const GlimmyError& exception, const std::string& outputDirectory) {
	Palette palette = colorsWanted(stderr) ? Palette::on() : Palette::off();
	std::cerr << renderReport({exception.diagnostic()}, outputDirectory, palette);
}
