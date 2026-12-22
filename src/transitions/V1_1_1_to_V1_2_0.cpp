// EnergyPlus 1.1.1 to 1.2.0
#include "../core/Transition.h"

namespace {

class V1_1_1_to_V1_2_0 final : public Transition
{
    using This = V1_1_1_to_V1_2_0;

public:
    V1_1_1_to_V1_2_0() : Transition("1.1.1", "1.2.0")
    {
        custom("desiccantDehumidifierSolid", &This::desiccantDehumidifierSolid);
    }

private:
    struct CoilData
    {
        Text name_;
        Text cType;
    };
    List<CoilData> coils;
    int numCoils = 0;

    void preprocess() override
    {
        numCoils = 0;
        for (int i = 1; i <= idf.size(); ++i) {
            if (!same(sub(idf[i].name, 1, 5), "COIL:")) continue;
            ++numCoils;
        }
        coils = List<CoilData>(numCoils);
        numCoils = 0;
        for (int i = 1; i <= idf.size(); ++i) {
            if (!same(sub(idf[i].name, 1, 5), "COIL:")) continue;
            ++numCoils;
            coils[numCoils].cType = idf[i].name;
            coils[numCoils].name_ = idf[i].alphas[1];
        }
    }

    // DESICCANT DEHUMIDIFIER:SOLID
    void desiccantDehumidifierSolid()
    {
        out(1, 10) = in(1, 10);
        out[11] = in[16];
        out[12] = " unknown ";
        out[13] = in[17];
        out[14] = " unknown ";
        out[15] = in[18];
        out[16] = in[19];
        if (!same(in[19], "DEFAULT")) {
            int vArgS = 17;
            for (int xCount = 20; xCount <= nFields; ++xCount) {
                out[vArgS] = in[xCount];
                ++vArgS;
            }
            nFields = nFields - 5 + 2;
        } else {
            nFields = 16;
        }
        for (int xCount = 1; xCount <= idf.size(); ++xCount) {
            if (!same(sub(idf[xCount].name, 1, 4), "COIL")) continue;
            if (same(idf[xCount].alphas[1], in[17])) {
                out[12] = idf[xCount].name;
                break;
            }
        }
        for (int xCount = 1; xCount <= idf.size(); ++xCount) {
            if (!same(sub(idf[xCount].name, 1, 3), "FAN")) continue;
            if (same(idf[xCount].alphas[1], in[18])) {
                out[14] = idf[xCount].name;
                break;
            }
        }
    }
};

} // namespace

std::unique_ptr<Transition> makeV1_1_1_to_V1_2_0() { return std::make_unique<V1_1_1_to_V1_2_0>(); }
