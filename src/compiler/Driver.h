#pragma once

#include <string>

namespace glimmy {

class Driver {
    public:
        int run(int argc, char** argv);
    
    private:
        int compileFile(const std::string& path, bool showTokens);
};

}  // namespace glimmy