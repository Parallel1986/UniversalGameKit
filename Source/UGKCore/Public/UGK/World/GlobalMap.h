#pragma once

#include "UGK/World/MapTypes.h"

#include <cmath>
#include <cstdint>
#include <optional>
#include <unordered_map>

namespace UGK
{
    struct FGlobalMapConfig final
    {
        double CellSizeMeters = 100.0;
        std::uint64_t Seed = 0;
    };

    struct FGlobalMapCell final
    {
        FGlobalCellCoord Coord;
        double ElevationMeters = 0.0;
        FTerrainTypeId TerrainType = 0;
        std::optional<FEntityId> RegionId;
        FHeightEdges EdgeHeights;
        FLandscapeLink Landscape;
    };

    // Sparse global grid data. Actual Landscape/mesh generation is owned by the
    // consuming game or renderer; this class stores only the association handle.
    class FGlobalMap final
    {
    public:
        explicit FGlobalMap(FGlobalMapConfig config = {}) noexcept
            : m_config(config)
        {
        }

        [[nodiscard]] bool IsValidConfig() const noexcept
        {
            return std::isfinite(m_config.CellSizeMeters) && m_config.CellSizeMeters > 0.0;
        }
        [[nodiscard]] double GetCellSizeMeters() const noexcept { return m_config.CellSizeMeters; }
        [[nodiscard]] std::uint64_t GetSeed() const noexcept { return m_config.Seed; }
        [[nodiscard]] std::size_t GetCellCount() const noexcept { return m_cells.size(); }

        [[nodiscard]] bool AddCell(const FGlobalMapCell& cell)
        {
            return IsValidConfig() && IsFinite(cell) && m_cells.emplace(cell.Coord, cell).second;
        }

        [[nodiscard]] bool UpdateCell(const FGlobalMapCell& cell)
        {
            const auto it = m_cells.find(cell.Coord);
            if (!IsValidConfig() || !IsFinite(cell) || it == m_cells.end())
            {
                return false;
            }
            it->second = cell;
            return true;
        }

        [[nodiscard]] const FGlobalMapCell* FindCell(FGlobalCellCoord coord) const noexcept
        {
            const auto it = m_cells.find(coord);
            return it == m_cells.end() ? nullptr : &it->second;
        }

        [[nodiscard]] bool BindLandscape(FGlobalCellCoord coord, FLandscapeLink link) noexcept
        {
            const auto it = m_cells.find(coord);
            if (it == m_cells.end() || !link.IsValid())
            {
                return false;
            }
            it->second.Landscape = link;
            return true;
        }

    private:
        [[nodiscard]] static bool IsFinite(const FGlobalMapCell& cell) noexcept
        {
            return std::isfinite(cell.ElevationMeters) &&
                std::isfinite(cell.EdgeHeights.NorthMeters) &&
                std::isfinite(cell.EdgeHeights.EastMeters) &&
                std::isfinite(cell.EdgeHeights.SouthMeters) &&
                std::isfinite(cell.EdgeHeights.WestMeters);
        }

        FGlobalMapConfig m_config;
        std::unordered_map<FGlobalCellCoord, FGlobalMapCell, FGridCoordHash> m_cells;
    };
}
