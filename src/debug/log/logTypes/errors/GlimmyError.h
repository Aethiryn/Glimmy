#pragma once
#include <stdexcept>
#include <utility>

#include "Diagnostic.h"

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
        Diagnostic& diagnostic() { return _diag; }

};