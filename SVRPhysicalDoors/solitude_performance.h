#pragma once
#include <string_view>

// Match original paths before model substitution. Skipping discovery alone
// would leave the dynamic bodies in Havok without a controller.
constexpr bool NativeSolitudeModel(bool enabled, std::string_view path) {
    constexpr std::string_view prefix = R"(architecture\solitude\doors\)";
    if (!enabled || !path.starts_with(prefix)) return false;
    path.remove_prefix(prefix.size());
    return path == "shousedoor01.nif" ||
           path == "shousedoor02.nif" ||
           path == "shousedoor03.nif" ||
           path == "sgatedoor.nif" ||
           path == "slgdoor01.nif" ||
           path == "shouseintdoor02load.nif" ||
           path == "ssingledoorint01load.nif" ||
           path == "smddoorholecei01.nif";
}
