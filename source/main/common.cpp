#include "common.h"

const char* fileToHeap(const char* file_path, const unsigned int num_chars_reserve, const bool null_terminated)
{
    std::ifstream file(file_path);
    CheckFileOpenStatus( file, file_path );
    HeapBuffer<char> file_data{num_chars_reserve, true};
    char file_char;
    while (file.get(file_char)) { file_data.push(file_char); }
    if (null_terminated) { file_data.push('\0'); }
    return file_data.data();
}