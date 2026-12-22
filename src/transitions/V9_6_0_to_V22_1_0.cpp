// EnergyPlus 9.6.0 to 22.1.0
#include "../core/Transition.h"

namespace {

class V9_6_0_to_V22_1_0 final : public Transition
{
    using This = V9_6_0_to_V22_1_0;

public:
    V9_6_0_to_V22_1_0() : Transition("9.6.0", "22.1.0") { on("PythonPlugin:SearchPaths", &This::pythonPluginSearchPaths); }

private:
    // PythonPlugin:SearchPaths
    void pythonPluginSearchPaths()
    {
        out(1, 3) = in(1, 3);
        out[4] = "Yes";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }
};

} // namespace

std::unique_ptr<Transition> makeV9_6_0_to_V22_1_0() { return std::make_unique<V9_6_0_to_V22_1_0>(); }
