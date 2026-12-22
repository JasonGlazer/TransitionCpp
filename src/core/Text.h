// Text: the string type used for every IDF field value.
//
// A Text is a small (pointer + length) view.  Values read from the IDF point straight into the
// input buffer, literals point at the literal, and anything built at run time is copied into an
// arena that lives until the current file is finished.  Copying a field is therefore just copying
// 16 bytes, which is most of what a transition does.
//
// Trailing blanks are never significant in an IDF, so a Text never has any.
#pragma once
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>

constexpr int MaxFieldLength = 500; // longest line / field value that is kept

class Text
{
public:
    constexpr Text() = default;
    template <size_t N> constexpr Text(const char (&literal)[N]) : p_(literal), n_(trimmed(literal, N - 1)) {}
    template <size_t N> Text(char (&buffer)[N]) = delete; // would dangle: build a std::string instead
    Text(std::string const &s) : Text(std::string_view(s)) {}
    Text(std::string_view s); // copies into the arena

    // A view of characters that are known to outlive the current file (input buffer, schema).
    static Text view(std::string_view s) { Text t; t.p_ = s.data(); t.n_ = trimmed(s.data(), s.size()); return t; }

    constexpr operator std::string_view() const { return {p_, n_}; }
    constexpr std::string_view sv() const { return {p_, n_}; }
    std::string str() const { return std::string(p_, n_); }
    constexpr bool empty() const { return n_ == 0; }
    constexpr int size() const { return static_cast<int>(n_); }
    constexpr const char *data() const { return p_; }

private:
    static constexpr uint32_t trimmed(const char *p, size_t n)
    {
        while (n > 0 && p[n - 1] == ' ') --n;
        return static_cast<uint32_t>(n);
    }
    const char *p_ = "";
    uint32_t n_ = 0;
};

inline bool operator==(Text const &a, Text const &b) { return a.sv() == b.sv(); }
inline bool operator!=(Text const &a, Text const &b) { return a.sv() != b.sv(); }

inline std::string operator+(Text const &a, Text const &b) { std::string r; r.reserve(a.size() + b.size()); r.append(a.sv()); r.append(b.sv()); return r; }
inline std::string operator+(const char *a, Text const &b) { std::string r(a); r.append(b.sv()); return r; }
inline std::string operator+(Text const &a, const char *b) { std::string r(a.sv()); r.append(b); return r; }
inline std::string operator+(Text const &a, std::string const &b) { std::string r(a.sv()); r.append(b); return r; }
inline std::string operator+(std::string a, Text const &b) { a.append(b.sv()); return a; }

// ---- memory that lives until the current input file is finished ----
void *arenaAllocate(size_t bytes); // 8-byte aligned
void arenaReset();

// ---- string helpers (positions are 1-based, 0 means "not found") ----
char upperChar(char c);
bool same(std::string_view a, std::string_view b);            // equal, ignoring case and trailing blanks
bool sameStart(std::string_view a, std::string_view prefix);  // a starts with prefix, ignoring case
std::string upper(std::string_view s);
std::string lower(std::string_view s);
std::string ltrim(std::string_view s);
std::string rtrim(std::string_view s);
std::string pad(std::string_view s, int width);               // blank-pad (or cut) to exactly width characters
std::string sub(std::string_view s, int first, int last);     // characters first..last
std::string sub(std::string_view s, int first);               // characters first..end
int find(std::string_view s, std::string_view what);          // first position of what
int rfind(std::string_view s, std::string_view what);         // last position of what
std::string cut(std::string_view s, int maxLength);           // at most maxLength characters
