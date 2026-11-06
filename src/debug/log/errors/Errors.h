#pragma once
#include <stdexcept>
#include <string>


inline const std::string errorTemplate = R"(              
 ======================================
 █                              _     █
███                            | |   ███
 █      ___ _ __ _ __ ___  _ __| |    █
███    / _ \ '__| '__/ _ \| '__| |   ███
 █    |  __/ |  | | | (_) | |  |_|    █
███    \___|_|  |_|  \___/|_|  (_)   ███
 █                                    █
 ======================================

    Plinx logged an error in:
    > $config_file_name

    Error traceback:
    > $error_location

 ======================================

  $error


)";



class GlimmyError: public std::runtime_error {
    private:
        int _row, _column;

    public:
        GlimmyError(const std::string& message, int row, int column);

        int getRow() const { return _row; }
        int getColumn() const { return _column; }
};