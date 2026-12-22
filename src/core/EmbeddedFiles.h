// The files of data/variables, which the build stores inside the program.
#pragma once
#include <cstddef>
#include <string_view>

struct EmbeddedFile
{
    const char *name;
    const unsigned char *data;
    size_t size;
};
extern EmbeddedFile const embeddedFiles[];
extern size_t const nEmbeddedFiles;

std::string_view embeddedFile(std::string_view name); // empty if there is no such file
