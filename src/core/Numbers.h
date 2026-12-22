// Reading and formatting numbers exactly as the original Fortran program does.
#pragma once
#include "Text.h"

extern bool macroInput; // an .imf file is being processed: macro text is accepted in place of numbers

double number(std::string_view text);              // 0 for blank, autosize or invalid text
double number(std::string_view text, bool &error); // error is set (or cleared) every time

// Fortran "list directed" formatting: 9 significant digits for float, 17 for double.
std::string toText(float v);
std::string toText(double v);
std::string toText(int v);
// The same text with the leading blanks that Fortran's WRITE(x,*) produces.
std::string toWideText(float v);
std::string toWideText(double v);
std::string toWideText(int v);

std::string fixed(double v, int decimals);            // Fortran F0.d: "1.500", ".500"
std::string fixed(double v, int width, int decimals); // Fortran Fw.d: right justified, stars if too wide
std::string integer(int v, int width, int minDigits = 1); // Fortran Iw.m

std::string roundDigits(float v, int decimals);
std::string roundDigits(double v, int decimals);
std::string roundDigits(int v, int decimals = 0);
std::string trimDigits(float v, int decimals);
std::string trimDigits(double v, int decimals);
std::string trimDigits(int v, int decimals = 0);
std::string trimZeros(float v);

double safeDivide(double a, double b);
