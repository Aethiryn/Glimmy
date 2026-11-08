#pragma once

#include "diagnostics/GlimmyError.h"

namespace glimmy {

class LexerError : public GlimmyError {
    using GlimmyError::GlimmyError;
};

}  // namespace glimmy
