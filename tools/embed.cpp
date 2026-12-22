// embed: stores files inside the program.
//     embed <output.cpp> <file>...
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>

int main(int argc, char **argv)
{
    if (argc < 3) return 1;
    std::FILE *f = std::fopen(argv[1], "w");
    if (!f) return 1;
    std::fprintf(f, "#include \"EmbeddedFiles.h\"\n");
    std::string list;
    for (int i = 2; i < argc; ++i) {
        std::ifstream in(argv[i], std::ios::binary);
        if (!in) {
            std::fprintf(stderr, "Cannot read %s\n", argv[i]);
            return 1;
        }
        std::string data((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()), name = argv[i];
        name = name.substr(name.find_last_of("/\\") + 1);
        std::fprintf(f, "static const unsigned char file%d[] = {", i);
        for (size_t k = 0; k < data.size(); ++k) std::fprintf(f, k % 40 ? "%d," : "\n%d,", static_cast<unsigned char>(data[k]));
        std::fprintf(f, "0};\n");
        list += "    {\"" + name + "\", file" + std::to_string(i) + ", " + std::to_string(data.size()) + "},\n";
    }
    std::fprintf(f, "EmbeddedFile const embeddedFiles[] = {\n%s};\nsize_t const nEmbeddedFiles = %d;\n", list.c_str(), argc - 2);
    return std::fclose(f);
}
