#pragma once
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>

inline std::uint64_t DoorExteriorCellKey(std::int32_t x, std::int32_t y)
{
    return (std::uint64_t(std::uint32_t(x)) << 32) | std::uint32_t(y);
}

inline std::optional<std::uint64_t> DoorExteriorPositionCellKey(double worldX, double worldY)
{
    constexpr double unitsPerCell = 4096.0;
    constexpr auto low = (std::numeric_limits<std::int32_t>::min)();
    constexpr auto high = (std::numeric_limits<std::int32_t>::max)();
    const double x = std::floor(worldX / unitsPerCell);
    const double y = std::floor(worldY / unitsPerCell);
    if (!(x >= low && x <= high && y >= low && y <= high)) {
        return std::nullopt;
    }
    return DoorExteriorCellKey(static_cast<std::int32_t>(x), static_cast<std::int32_t>(y));
}
