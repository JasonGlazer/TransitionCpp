#include "Text.h"
#include <memory>
#include <vector>

namespace {
struct Block { std::unique_ptr<char[]> data; size_t size; };
std::vector<Block> blocks;
size_t currentBlock = 0, used = 0;

struct UpperTable
{
    char t[256];
    UpperTable()
    {
        for (int i = 0; i < 256; ++i) t[i] = static_cast<char>(i);
        for (int i = 'a'; i <= 'z'; ++i) t[i] = static_cast<char>(i - 32);
        // accented Latin-1 letters, as in the original program
        for (int i = 0xE0; i <= 0xFE; ++i) if (i != 0xF7) t[i] = static_cast<char>(i - 32);
    }
} const table;
} // namespace

void *arenaAllocate(size_t bytes)
{
    bytes = (bytes + 7) & ~size_t(7);
    while (true) {
        if (currentBlock < blocks.size()) {
            if (used + bytes <= blocks[currentBlock].size) {
                void *p = blocks[currentBlock].data.get() + used;
                used += bytes;
                return p;
            }
            ++currentBlock;
            used = 0;
        } else {
            size_t size = bytes > (1u << 20) ? bytes : (1u << 20);
            blocks.push_back({std::unique_ptr<char[]>(new char[size]), size});
            used = 0;
        }
    }
}
void arenaReset() { currentBlock = 0; used = 0; }

Text::Text(std::string_view s)
{
    size_t n = trimmed(s.data(), s.size() > size_t(MaxFieldLength) ? size_t(MaxFieldLength) : s.size());
    if (n == 0) return;
    char *p = static_cast<char *>(arenaAllocate(n));
    std::memcpy(p, s.data(), n);
    p_ = p;
    n_ = static_cast<uint32_t>(n);
}

char upperChar(char c) { return table.t[static_cast<unsigned char>(c)]; }
static std::string_view trimView(std::string_view s) { while (!s.empty() && s.back() == ' ') s.remove_suffix(1); return s; }

bool same(std::string_view a, std::string_view b)
{
    a = trimView(a); b = trimView(b);
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) if (upperChar(a[i]) != upperChar(b[i])) return false;
    return true;
}
bool sameStart(std::string_view a, std::string_view prefix) { return a.size() >= prefix.size() && same(a.substr(0, prefix.size()), prefix); }
std::string upper(std::string_view s) { std::string r(trimView(s)); for (char &c : r) c = upperChar(c); return r; }
std::string lower(std::string_view s)
{
    std::string r(trimView(s));
    for (char &c : r) if (c >= 'A' && c <= 'Z') c += 32;
    return r;
}
std::string ltrim(std::string_view s) { s = trimView(s); while (!s.empty() && s.front() == ' ') s.remove_prefix(1); return std::string(s); }
std::string rtrim(std::string_view s) { return std::string(trimView(s)); }
std::string pad(std::string_view s, int width) { std::string r(s); r.resize(width, ' '); return r; }
std::string sub(std::string_view s, int first, int last)
{
    if (first < 1) first = 1;
    if (last > static_cast<int>(s.size())) last = static_cast<int>(s.size());
    if (last < first) return {};
    return rtrim(s.substr(first - 1, last - first + 1));
}
std::string sub(std::string_view s, int first) { return sub(s, first, static_cast<int>(s.size())); }
int find(std::string_view s, std::string_view what) { auto p = s.find(what); return p == std::string_view::npos ? 0 : static_cast<int>(p) + 1; }
int rfind(std::string_view s, std::string_view what) { auto p = s.rfind(what); return p == std::string_view::npos ? 0 : static_cast<int>(p) + 1; }
std::string cut(std::string_view s, int maxLength) { return rtrim(s.substr(0, maxLength)); }
