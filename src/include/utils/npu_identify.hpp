/// \file npu_identify.hpp
/// \brief Identifies which Ryzen AI part the host NPU belongs to.
/// \note Every XDNA2 part runs the same NPU2 kernels shipped in xclbins/, so the
///       codename produced here is a human-readable label only: it never gates
///       execution, and an unrecognised part simply keeps the generic "XDNA2".
#pragma once

#include <cstddef>
#include <fstream>
#include <string>

#ifdef _WIN32
#include "wmi_helper.hpp"
#endif

namespace npu_identify {

///@brief Read the host CPU brand string, for example
///       "AMD Ryzen AI 9 370 w/ Radeon 890M".
///@return the brand string, or an empty string when it cannot be read.
inline std::string cpu_brand_string() {
#ifdef _WIN32
    wmi::WMIConnection wmi_conn;
    if (!wmi_conn.is_valid()) {
        return "";
    }
    std::string brand;
    wmi_conn.query(L"SELECT Name FROM Win32_Processor", [&brand](IWbemClassObject* pObj) {
        if (brand.empty()) {
            brand = wmi::get_property_string(pObj, L"Name");
        }
    });
    return brand;
#else
    std::ifstream cpuinfo("/proc/cpuinfo");
    std::string line;
    while (std::getline(cpuinfo, line)) {
        const std::string key = "model name";
        if (line.compare(0, key.size(), key) != 0) {
            continue;
        }
        std::size_t colon = line.find(':');
        if (colon == std::string::npos) {
            return "";
        }
        std::string brand = line.substr(colon + 1);
        std::size_t first = brand.find_first_not_of(" \t");
        std::size_t last = brand.find_last_not_of(" \t\r");
        if (first == std::string::npos) {
            return "";
        }
        return brand.substr(first, last - first + 1);
    }
    return "";
#endif
}

///@brief Map a CPU brand string to the Ryzen AI NPU codename.
///@param brand the CPU brand string, as returned by cpu_brand_string()
///@return the codename (for example "Strix Point"), or an empty string.
///@note The mapping follows the Ryzen AI model numbering: the AI Max 300 series
///      is Strix Halo, 3xx parts from 360 up are Strix Point while the lower
///      tiers are Kraken Point, and the 400 series is Gorgon Point.
inline std::string codename_from_cpu_brand(const std::string& brand) {
    if (brand.find("Ryzen AI Max") != std::string::npos) {
        return "Strix Halo";
    }
    if (brand.find("Z2 Extreme") != std::string::npos) {
        return "Strix Point";
    }
    if (brand.find("Ryzen AI") == std::string::npos) {
        return "";
    }
    // Model number after the tier, e.g. "Ryzen AI 9 HX 370" -> 370.
    std::size_t pos = brand.find("Ryzen AI");
    int model = -1;
    while (pos != std::string::npos && model < 0) {
        pos = brand.find_first_of("0123456789", pos);
        if (pos == std::string::npos) {
            break;
        }
        std::size_t end = brand.find_first_not_of("0123456789", pos);
        std::string token = brand.substr(pos, end - pos);
        if (token.size() == 3) {
            model = std::stoi(token);
        }
        pos = end;
    }
    if (model >= 400) {
        return "Gorgon Point";
    }
    if (model >= 360) {
        return "Strix Point";
    }
    if (model >= 300) {
        return "Kraken Point";
    }
    return "";
}

///@brief Codename of the NPU paired with the host CPU.
///@return the codename, or an empty string when the part is not recognised.
inline std::string npu_codename() {
    return codename_from_cpu_brand(cpu_brand_string());
}

} // namespace npu_identify
