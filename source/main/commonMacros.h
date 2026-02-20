#pragma once

#include "common.h"

#ifdef NDEBUG
    #define CheckFileOpenStatus( file, file_path );

#else
    #define CheckFileOpenStatus( file, file_path ) do { \
        if (!(file).is_open()) { \
            std::cerr << "Common Error: failed to open file path [" << (file_path) << "] in file [" << __FILE__ << "] at line [" << __LINE__ << ']' << std::endl; } \
    } while (0);

#endif