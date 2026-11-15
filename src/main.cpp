#include "compiler/Driver.h"

int main(int argc, char** argv) {
    glimmy::Driver driver;
    driver.run(argc, argv);

    return 0;
}