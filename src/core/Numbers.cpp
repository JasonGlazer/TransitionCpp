#include "Numbers.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>

bool macroInput = false;

double number(std::string_view text) { bool ignored; return number(text, ignored); }

double number(std::string_view text, bool &error)
{
    error = false;
    while (!text.empty() && text.front() == ' ') text.remove_prefix(1);
    while (!text.empty() && text.back() == ' ') text.remove_suffix(1);
    if (text.empty() || same(text, "AUTOSIZE") || same(text, "AUTOCALCULATE")) return 0.0;
    if (text.find_first_not_of("0123456789.+-EeDd\t") != std::string_view::npos) {
        if (macroInput && text.find_first_not_of("[]#") != std::string_view::npos) return 99999.0;
        error = true;
        return 0.0;
    }
    // [sign] digits [. digits] [exponent], where the exponent letter may be missing (1+3 is 1000)
    char buffer[600];
    size_t n = 0, i = 0;
    auto digits = [&] { size_t count = 0; while (i < text.size() && text[i] >= '0' && text[i] <= '9') { buffer[n++] = text[i++]; ++count; } return count; };
    auto sign = [&] { if (i < text.size() && (text[i] == '+' || text[i] == '-')) { buffer[n++] = text[i++]; return true; } return false; };
    sign();
    size_t count = digits();
    if (i < text.size() && text[i] == '.') { buffer[n++] = text[i++]; count += digits(); }
    bool good = count > 0;
    if (good && i < text.size()) {
        bool letter = std::string_view("EeDd").find(text[i]) != std::string_view::npos;
        if (letter) ++i;
        buffer[n++] = 'e';
        bool signedExponent = sign();
        good = (letter || signedExponent) && digits() > 0 && i == text.size();
    }
    if (good) {
        buffer[n] = 0;
        return std::strtod(buffer, nullptr);
    }
    error = true;
    return 0.0;
}

static std::string listDirected(double v, int digits, int exponentDigits)
{
    char s[64];
    if (std::isnan(v)) return "NaN";
    if (v == 0.0) { std::snprintf(s, sizeof s, "%.*f", digits - 1, v); return s; }
    std::snprintf(s, sizeof s, "%.*e", digits - 1, v);
    char *e = std::strchr(s, 'e');
    int exponent = std::atoi(e + 1);
    if (exponent < -1 || exponent >= digits) {
        std::snprintf(e, 16, "E%c%0*d", exponent < 0 ? '-' : '+', exponentDigits, std::abs(exponent));
        return s;
    }
    int decimals = exponent < 0 ? digits : digits - 1 - exponent;
    std::snprintf(s, sizeof s, "%.*f", decimals, v);
    std::string r(s);
    if (decimals == 0) r += '.';
    return r;
}
static std::string widen(std::string s, int width)
{
    if (s.find('E') != std::string::npos) return std::string(s[0] == '-' ? 2 : 3, ' ') + s;
    return static_cast<int>(s.size()) < width ? std::string(width - s.size(), ' ') + s : s;
}
std::string toText(float v) { return listDirected(v, 9, 2); }
std::string toText(double v) { return listDirected(v, 17, 3); }
std::string toText(int v) { return std::to_string(v); }
std::string toWideText(float v) { return widen(toText(v), 13); }
std::string toWideText(double v) { return widen(toText(v), 21); }
std::string toWideText(int v) { return widen(toText(v), 12); }

std::string fixed(double v, int decimals)
{
    char s[400];
    std::snprintf(s, sizeof s, "%.*f", decimals, v);
    std::string r(s);
    size_t zero = r[0] == '-' ? 1 : 0;
    if (r[zero] == '0' && r.size() > zero + 1 && decimals > 0) r.erase(zero, 1);
    return r;
}
std::string fixed(double v, int width, int decimals)
{
    char s[400];
    std::snprintf(s, sizeof s, "%.*f", decimals, v);
    std::string r(s);
    if (static_cast<int>(r.size()) > width) r = fixed(v, decimals);
    if (static_cast<int>(r.size()) > width) return std::string(width, '*');
    return std::string(width - r.size(), ' ') + r;
}
std::string integer(int v, int width, int minDigits)
{
    std::string r = std::to_string(std::abs(v));
    if (static_cast<int>(r.size()) < minDigits) r.insert(0, minDigits - r.size(), '0');
    if (v < 0) r.insert(0, 1, '-');
    if (width == 0) return r;
    if (static_cast<int>(r.size()) > width) return std::string(width, '*');
    return std::string(width - r.size(), ' ') + r;
}

// Splits a list-directed number into its digits and its exponent text ("E-03", or nothing).
template <class T> static std::string mantissa(T v, std::string &exponent)
{
    std::string s = v != T(0) ? toText(v) : std::string("0.0000000000000000000000000");
    auto e = s.find('E');
    exponent = e == std::string::npos ? std::string() : s.substr(e);
    if (e != std::string::npos) s.resize(e);
    return s;
}
static std::string keepDecimals(std::string s, int decimals, std::string const &exponent)
{
    size_t dot = s.find('.');
    if (decimals > 0 || !exponent.empty()) return s.substr(0, dot + 1 + decimals) + exponent;
    return s.substr(0, dot);
}
template <class T> static std::string trimmedNumber(T v, int decimals)
{
    if (std::isnan(v)) return "NAN";
    std::string exponent, s = mantissa(v, exponent);
    return keepDecimals(s, decimals, exponent);
}
// Rounds the decimal digits as written (not the binary value), carrying as needed: 9.99 -> 10.0
template <class T> static std::string roundedNumber(T v, int decimals)
{
    if (std::isnan(v)) return "NAN";
    std::string exponent, s = mantissa(v, exponent);
    size_t next = s.find('.') + 1 + decimals;
    if (next < s.size() && s[next] >= '5') {
        size_t i = next;
        bool carry = true;
        while (carry && i > 0) {
            --i;
            if (s[i] == '.') continue;
            if (s[i] == '-') { ++i; break; }
            if (s[i] == '9') s[i] = '0';
            else { ++s[i]; carry = false; }
        }
        if (carry) s.insert(i, 1, '1');
    }
    return keepDecimals(s, decimals, exponent);
}
std::string roundDigits(float v, int decimals) { return roundedNumber(v, decimals); }
std::string roundDigits(double v, int decimals) { return roundedNumber(v, decimals); }
std::string roundDigits(int v, int) { return toText(v); }
std::string trimDigits(float v, int decimals) { return trimmedNumber(v, decimals); }
std::string trimDigits(double v, int decimals) { return trimmedNumber(v, decimals); }
std::string trimDigits(int v, int) { return toText(v); }

std::string trimZeros(float v)
{
    std::string s = v != 0.0f ? toText(v) : std::string("0.");
    if (s.find('E') != std::string::npos) return s;
    while (s.back() == '0') s.pop_back();
    return s;
}

double safeDivide(double a, double b)
{
    double const small = 1.0e-10;
    return std::fabs(b) < small ? a / std::copysign(small, b) : a / b;
}
