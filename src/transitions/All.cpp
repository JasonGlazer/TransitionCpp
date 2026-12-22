// The list of all transitions, oldest first.  Add the newest one at the end.
#include "../core/Transition.h"

std::unique_ptr<Transition> makeV1_0_0_to_V1_0_1();
std::unique_ptr<Transition> makeV1_0_1_to_V1_0_2();
std::unique_ptr<Transition> makeV1_0_2_to_V1_0_3();
std::unique_ptr<Transition> makeV1_0_3_to_V1_1_0();
std::unique_ptr<Transition> makeV1_1_0_to_V1_1_1();
std::unique_ptr<Transition> makeV1_1_1_to_V1_2_0();
std::unique_ptr<Transition> makeV1_2_0_to_V1_2_1();
std::unique_ptr<Transition> makeV1_2_1_to_V1_2_2();
std::unique_ptr<Transition> makeV1_2_2_to_V1_2_3();
std::unique_ptr<Transition> makeV1_2_3_to_V1_3_0();
std::unique_ptr<Transition> makeV1_3_0_to_V1_4_0();
std::unique_ptr<Transition> makeV1_4_0_to_V2_0_0();
std::unique_ptr<Transition> makeV2_0_0_to_V2_1_0();
std::unique_ptr<Transition> makeV2_1_0_to_V2_2_0();
std::unique_ptr<Transition> makeV2_2_0_to_V3_0_0();
std::unique_ptr<Transition> makeV3_0_0_to_V3_1_0();
std::unique_ptr<Transition> makeV3_1_0_to_V4_0_0();
std::unique_ptr<Transition> makeV4_0_0_to_V5_0_0();
std::unique_ptr<Transition> makeV5_0_0_to_V6_0_0();
std::unique_ptr<Transition> makeV6_0_0_to_V7_0_0();
std::unique_ptr<Transition> makeV7_0_0_to_V7_1_0();
std::unique_ptr<Transition> makeV7_1_0_to_V7_2_0();
std::unique_ptr<Transition> makeV7_2_0_to_V8_0_0();
std::unique_ptr<Transition> makeV8_0_0_to_V8_1_0();
std::unique_ptr<Transition> makeV8_1_0_to_V8_2_0();
std::unique_ptr<Transition> makeV8_2_0_to_V8_3_0();
std::unique_ptr<Transition> makeV8_3_0_to_V8_4_0();
std::unique_ptr<Transition> makeV8_4_0_to_V8_5_0();
std::unique_ptr<Transition> makeV8_5_0_to_V8_6_0();
std::unique_ptr<Transition> makeV8_6_0_to_V8_7_0();
std::unique_ptr<Transition> makeV8_7_0_to_V8_8_0();
std::unique_ptr<Transition> makeV8_8_0_to_V8_9_0();
std::unique_ptr<Transition> makeV8_9_0_to_V9_0_0();
std::unique_ptr<Transition> makeV9_0_0_to_V9_1_0();
std::unique_ptr<Transition> makeV9_1_0_to_V9_2_0();
std::unique_ptr<Transition> makeV9_2_0_to_V9_3_0();
std::unique_ptr<Transition> makeV9_3_0_to_V9_4_0();
std::unique_ptr<Transition> makeV9_4_0_to_V9_5_0();
std::unique_ptr<Transition> makeV9_5_0_to_V9_6_0();
std::unique_ptr<Transition> makeV9_6_0_to_V22_1_0();
std::unique_ptr<Transition> makeV22_1_0_to_V22_2_0();
std::unique_ptr<Transition> makeV22_2_0_to_V23_1_0();
std::unique_ptr<Transition> makeV23_1_0_to_V23_2_0();
std::unique_ptr<Transition> makeV23_2_0_to_V24_1_0();
std::unique_ptr<Transition> makeV24_1_0_to_V24_2_0();
std::unique_ptr<Transition> makeV24_2_0_to_V25_1_0();
std::unique_ptr<Transition> makeV25_1_0_to_V25_2_0();
std::unique_ptr<Transition> makeV25_2_0_to_V26_1_0();
std::unique_ptr<Transition> makeV26_1_0_to_V26_2_0();
std::unique_ptr<Transition> makeV26_2_0_to_V27_1_0();

static struct
{
    const char *oldVersion, *newVersion;
    std::unique_ptr<Transition> (*make)();
} const transitions[] = {
    {"1.0.0", "1.0.1", makeV1_0_0_to_V1_0_1},
    {"1.0.1", "1.0.2", makeV1_0_1_to_V1_0_2},
    {"1.0.2", "1.0.3", makeV1_0_2_to_V1_0_3},
    {"1.0.3", "1.1.0", makeV1_0_3_to_V1_1_0},
    {"1.1.0", "1.1.1", makeV1_1_0_to_V1_1_1},
    {"1.1.1", "1.2.0", makeV1_1_1_to_V1_2_0},
    {"1.2.0", "1.2.1", makeV1_2_0_to_V1_2_1},
    {"1.2.1", "1.2.2", makeV1_2_1_to_V1_2_2},
    {"1.2.2", "1.2.3", makeV1_2_2_to_V1_2_3},
    {"1.2.3", "1.3.0", makeV1_2_3_to_V1_3_0},
    {"1.3.0", "1.4.0", makeV1_3_0_to_V1_4_0},
    {"1.4.0", "2.0.0", makeV1_4_0_to_V2_0_0},
    {"2.0.0", "2.1.0", makeV2_0_0_to_V2_1_0},
    {"2.1.0", "2.2.0", makeV2_1_0_to_V2_2_0},
    {"2.2.0", "3.0.0", makeV2_2_0_to_V3_0_0},
    {"3.0.0", "3.1.0", makeV3_0_0_to_V3_1_0},
    {"3.1.0", "4.0.0", makeV3_1_0_to_V4_0_0},
    {"4.0.0", "5.0.0", makeV4_0_0_to_V5_0_0},
    {"5.0.0", "6.0.0", makeV5_0_0_to_V6_0_0},
    {"6.0.0", "7.0.0", makeV6_0_0_to_V7_0_0},
    {"7.0.0", "7.1.0", makeV7_0_0_to_V7_1_0},
    {"7.1.0", "7.2.0", makeV7_1_0_to_V7_2_0},
    {"7.2.0", "8.0.0", makeV7_2_0_to_V8_0_0},
    {"8.0.0", "8.1.0", makeV8_0_0_to_V8_1_0},
    {"8.1.0", "8.2.0", makeV8_1_0_to_V8_2_0},
    {"8.2.0", "8.3.0", makeV8_2_0_to_V8_3_0},
    {"8.3.0", "8.4.0", makeV8_3_0_to_V8_4_0},
    {"8.4.0", "8.5.0", makeV8_4_0_to_V8_5_0},
    {"8.5.0", "8.6.0", makeV8_5_0_to_V8_6_0},
    {"8.6.0", "8.7.0", makeV8_6_0_to_V8_7_0},
    {"8.7.0", "8.8.0", makeV8_7_0_to_V8_8_0},
    {"8.8.0", "8.9.0", makeV8_8_0_to_V8_9_0},
    {"8.9.0", "9.0.0", makeV8_9_0_to_V9_0_0},
    {"9.0.0", "9.1.0", makeV9_0_0_to_V9_1_0},
    {"9.1.0", "9.2.0", makeV9_1_0_to_V9_2_0},
    {"9.2.0", "9.3.0", makeV9_2_0_to_V9_3_0},
    {"9.3.0", "9.4.0", makeV9_3_0_to_V9_4_0},
    {"9.4.0", "9.5.0", makeV9_4_0_to_V9_5_0},
    {"9.5.0", "9.6.0", makeV9_5_0_to_V9_6_0},
    {"9.6.0", "22.1.0", makeV9_6_0_to_V22_1_0},
    {"22.1.0", "22.2.0", makeV22_1_0_to_V22_2_0},
    {"22.2.0", "23.1.0", makeV22_2_0_to_V23_1_0},
    {"23.1.0", "23.2.0", makeV23_1_0_to_V23_2_0},
    {"23.2.0", "24.1.0", makeV23_2_0_to_V24_1_0},
    {"24.1.0", "24.2.0", makeV24_1_0_to_V24_2_0},
    {"24.2.0", "25.1.0", makeV24_2_0_to_V25_1_0},
    {"25.1.0", "25.2.0", makeV25_1_0_to_V25_2_0},
    {"25.2.0", "26.1.0", makeV25_2_0_to_V26_1_0},
    {"26.1.0", "26.2.0", makeV26_1_0_to_V26_2_0},
    {"26.2.0", "27.1.0", makeV26_2_0_to_V27_1_0},
};

std::unique_ptr<Transition> Transition::from(std::string_view oldVersion)
{
    for (auto const &t : transitions) if (oldVersion == t.oldVersion) return t.make();
    return nullptr;
}

std::vector<std::string> Transition::versions()
{
    std::vector<std::string> v{transitions[0].oldVersion};
    for (auto const &t : transitions) v.push_back(t.newVersion);
    return v;
}
