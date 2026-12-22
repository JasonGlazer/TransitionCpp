#include "Json.h"
#include <algorithm>
#include <cstdlib>
#include <stdexcept>

namespace {
struct Reader
{
    std::string_view s;
    size_t p = 0;

    [[noreturn]] void fail(const char *what) const
    {
        throw std::runtime_error("line " + std::to_string(1 + std::count(s.begin(), s.begin() + std::min(p, s.size()), '\n')) + ": " + what);
    }
    char next()
    {
        while (p < s.size() && (s[p] == ' ' || s[p] == '\n' || s[p] == '\r' || s[p] == '\t')) ++p;
        return p < s.size() ? s[p] : '\0';
    }
    void expect(char c)
    {
        if (next() != c) fail((std::string("expected ") + c).c_str());
        ++p;
    }
    bool more(char close) // after an element: a comma or the end
    {
        if (next() == ',') { ++p; return true; }
        expect(close);
        return false;
    }
    std::string string()
    {
        expect('"');
        std::string r;
        for (; p < s.size() && s[p] != '"'; ++p) {
            if (s[p] != '\\') { r += s[p]; continue; }
            if (++p >= s.size()) break;
            char c = s[p];
            if (c == 'n') r += '\n';
            else if (c == 't') r += '\t';
            else if (c == '"' || c == '\\' || c == '/') r += c;
            else fail("escape that is not supported");
        }
        expect('"');
        return r;
    }
    Json value()
    {
        Json v;
        char c = next();
        if (c == '{') {
            v.kind = Json::Object;
            ++p;
            if (next() == '}') { ++p; return v; }
            do {
                next();
                std::string name = string();
                expect(':');
                v.members.emplace_back(std::move(name), value());
            } while (more('}'));
        } else if (c == '[') {
            v.kind = Json::Array;
            ++p;
            if (next() == ']') { ++p; return v; }
            do v.items.push_back(value());
            while (more(']'));
        } else if (c == '"') {
            v.kind = Json::String;
            v.text = string();
        } else if (s.substr(p, 4) == "true" || s.substr(p, 5) == "false") {
            v.kind = Json::Bool;
            v.truth = c == 't';
            p += v.truth ? 4 : 5;
        } else if (s.substr(p, 4) == "null") p += 4;
        else {
            v.kind = Json::Number;
            size_t end = s.find_first_not_of("+-0123456789.eE", p);
            v.text = std::string(s.substr(p, end - p));
            if (v.text.empty()) fail("unexpected character");
            v.number = std::strtod(v.text.c_str(), nullptr);
            p += v.text.size();
        }
        return v;
    }
};
} // namespace

Json Json::parse(std::string_view text)
{
    Reader r{text};
    Json v = r.value();
    if (r.next()) r.fail("text after the end");
    return v;
}
