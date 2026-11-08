#pragma once
#include <stdexcept>
#include <utility>

#include "diagnostics/Diagnostic.h"

namespace glimmy {

class GlimmyError : public std::runtime_error {
    private:
        Diagnostic _diag;

    public:
        explicit GlimmyError(Diagnostic diagnostic)
            : std::runtime_error(
                diagnostic.title + ": " + diagnostic.message),
                _diag(std::move(diagnostic)
            ) { }

        const Diagnostic& diagnostic() const { return _diag; }

        // Permet à l'appelant (Compiler) de compléter file et sourceLine
        Diagnostic& diagnostic() { return _diag; }
};

}  // namespace glimmy
