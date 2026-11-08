#include "Log.h"

#include <iostream>

#include "reporting/Report.h"

namespace glimmy {

void error(const GlimmyError& exception, std::ostream& output, const std::string& outputDirectory) {
    output << renderReport({exception.diagnostic()}, outputDirectory, Palette::off());
}

void error(const GlimmyError& exception, const std::string& outputDirectory) {
	Palette palette = colorsWanted(stderr) ? Palette::on() : Palette::off();
	std::cerr << renderReport({exception.diagnostic()}, outputDirectory, palette);
}

}  // namespace glimmy
