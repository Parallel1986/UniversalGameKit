#pragma once

#include "UGK/EntityId.h"

#include <cstddef>
#include <cstdint>
#include <functional>

namespace UGK
{
    struct FGridCoord final
    {
        std::int32_t X = 0;
        std::int32_t Y = 0;

        [[nodiscard]] constexpr bool operator==(const FGridCoord& other) const noexcept
        {
            return X == other.X && Y == other.Y;
        }
        [[nodiscard]] constexpr bool operator!=(const FGridCoord& other) const noexcept
        {
            return !(*this == other);
        }
    };

    struct FGridCoordHash final
    {
        [[nodiscard]] std::size_t operator()(const FGridCoord& coord) const noexcept
        {
            const auto x = static_cast<std::uint64_t>(static_cast<std::uint32_t>(coord.X));
            const auto y = static_cast<std::uint64_t>(static_cast<std::uint32_t>(coord.Y));
            return std::hash<std::uint64_t>{}((x << 32U) | y);
        }
    };

    using FGlobalCellCoord = FGridCoord;
    using FDistrictChunkCoord = FGridCoord;
    using FTerrainTypeId = std::uint32_t;

    struct FHeightEdges final
    {
        double NorthMeters = 0.0;
        double EastMeters = 0.0;
        double SouthMeters = 0.0;
        double WestMeters = 0.0;
    };

    // Opaque bridge between data-only UGK and a renderer/engine-generated patch.
    struct FLandscapeLink final
    {
        std::uint64_t PatchId = 0;
        std::uint64_t ExternalHandle = 0;

        [[nodiscard]] constexpr bool IsValid() const noexcept { return PatchId != 0; }
    };
}
