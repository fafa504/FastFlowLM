#include "utils/npu_identify.hpp"

#include <iostream>
#include <string>

namespace {

struct Case {
    const char* brand;
    const char* want;
};

///@brief Cover every codename plus the parts that must stay unrecognised.
const Case cases[] = {
    {"AMD Ryzen AI 9 370 w/ Radeon 890M", "Strix Point"},
    {"AMD Ryzen AI 9 HX 370 w/ Radeon 890M", "Strix Point"},
    {"AMD Ryzen AI 9 365 w/ Radeon 880M", "Strix Point"},
    {"AMD Ryzen AI 7 PRO 360 w/ Radeon 880M", "Strix Point"},
    {"AMD Ryzen Z2 Extreme", "Strix Point"},
    {"AMD Ryzen AI 7 350 w/ Radeon 860M", "Kraken Point"},
    {"AMD Ryzen AI 5 340 w/ Radeon 840M", "Kraken Point"},
    {"AMD Ryzen AI Max+ 395 w/ Radeon 8060S", "Strix Halo"},
    {"AMD Ryzen AI 9 465 w/ Radeon 890M", "Gorgon Point"},
    {"AMD Ryzen 7 7840U w/ Radeon 780M", ""},
    {"13th Gen Intel(R) Core(TM) i9-13900H", ""},
    {"", ""},
};

} // namespace

int main() {
    int failures = 0;
    for (const auto& c : cases) {
        const std::string got = npu_identify::codename_from_cpu_brand(c.brand);
        if (got != c.want) {
            std::cout << "FAIL '" << c.brand << "' -> '" << got
                      << "', expected '" << c.want << "'" << std::endl;
            failures++;
        }
        else {
            std::cout << "ok   '" << c.brand << "' -> '" << got << "'" << std::endl;
        }
    }

    std::cout << "host brand: '" << npu_identify::cpu_brand_string() << "'" << std::endl;
    std::cout << "host NPU:   '" << npu_identify::npu_codename() << "'" << std::endl;

    if (failures > 0) {
        std::cout << failures << " case(s) failed" << std::endl;
        return 1;
    }
    std::cout << "all cases passed" << std::endl;
    return 0;
}
