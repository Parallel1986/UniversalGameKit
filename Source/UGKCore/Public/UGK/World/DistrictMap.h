#pragma once

#include "UGK/World/GlobalMap.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <unordered_map>

namespace UGK
{
    struct FDistrictMapConfig final
    {
        FEntityId RegionId;
        FGlobalCellCoord CenterGlobalCell;
        double ChunkSizeMeters = 100.0;
    };

    struct FDistrictChunk final
    {
        FDistrictChunkCoord LocalCoord;
        FGlobalCellCoord GlobalCellCoord;
        double ElevationMeters = 0.0;
        FTerrainTypeId TerrainType = 0;
        FHeightEdges EdgeHeights;
        FLandscapeLink Landscape;
    };

    // District-local grid aligned to the global grid. Local (0, 0) is the
    // global cell at the city center; local coordinates are integer offsets.
    class FDistrictMap final
    {
    public:
        explicit FDistrictMap(FDistrictMapConfig config) noexcept
            : m_config(config)
        {
        }

        [[nodiscard]] bool IsValidConfig() const noexcept
        {
            return m_config.RegionId.IsValid() && std::isfinite(m_config.ChunkSizeMeters) &&
                m_config.ChunkSizeMeters > 0.0;
        }
        [[nodiscard]] FEntityId GetRegionId() const noexcept { return m_config.RegionId; }
        [[nodiscard]] std::size_t GetChunkCount() const noexcept { return m_chunks.size(); }

        [[nodiscard]] std::optional<FGlobalCellCoord> ToGlobalCoord(FDistrictChunkCoord localCoord) const noexcept
        {
            const std::int64_t x = static_cast<std::int64_t>(m_config.CenterGlobalCell.X) + localCoord.X;
            const std::int64_t y = static_cast<std::int64_t>(m_config.CenterGlobalCell.Y) + localCoord.Y;
            if (x < std::numeric_limits<std::int32_t>::min() || x > std::numeric_limits<std::int32_t>::max() ||
                y < std::numeric_limits<std::int32_t>::min() || y > std::numeric_limits<std::int32_t>::max())
            {
                return std::nullopt;
            }
            return FGlobalCellCoord{static_cast<std::int32_t>(x), static_cast<std::int32_t>(y)};
        }

        [[nodiscard]] bool AddChunkFromGlobal(
            const FGlobalMap& globalMap,
            FDistrictChunkCoord localCoord,
            FLandscapeLink generatedLandscape = {})
        {
            if (!IsValidConfig() || m_chunks.find(localCoord) != m_chunks.end())
            {
                return false;
            }
            const double tolerance = std::numeric_limits<double>::epsilon() *
                std::max(m_config.ChunkSizeMeters, globalMap.GetCellSizeMeters()) * 8.0;
            if (std::abs(m_config.ChunkSizeMeters - globalMap.GetCellSizeMeters()) > tolerance)
            {
                return false;
            }

            const auto globalCoord = ToGlobalCoord(localCoord);
            if (!globalCoord)
            {
                return false;
            }
            const FGlobalMapCell* source = globalMap.FindCell(*globalCoord);
            if (source == nullptr || source->RegionId != std::optional<FEntityId>{m_config.RegionId})
            {
                return false;
            }

            FDistrictChunk chunk;
            chunk.LocalCoord = localCoord;
            chunk.GlobalCellCoord = *globalCoord;
            chunk.ElevationMeters = source->ElevationMeters;
            chunk.TerrainType = source->TerrainType;
            chunk.EdgeHeights = source->EdgeHeights;
            chunk.Landscape = generatedLandscape.IsValid() ? generatedLandscape : source->Landscape;

            CopyNeighborEdge(chunk, localCoord, 0, 1, ESide::North);
            CopyNeighborEdge(chunk, localCoord, 1, 0, ESide::East);
            CopyNeighborEdge(chunk, localCoord, 0, -1, ESide::South);
            CopyNeighborEdge(chunk, localCoord, -1, 0, ESide::West);
            return m_chunks.emplace(localCoord, chunk).second;
        }

        [[nodiscard]] const FDistrictChunk* FindChunk(FDistrictChunkCoord coord) const noexcept
        {
            const auto it = m_chunks.find(coord);
            return it == m_chunks.end() ? nullptr : &it->second;
        }

    private:
        enum class ESide : std::uint8_t { North, East, South, West };

        void CopyNeighborEdge(
            FDistrictChunk& chunk,
            FDistrictChunkCoord localCoord,
            std::int32_t offsetX,
            std::int32_t offsetY,
            ESide side) const noexcept
        {
            const std::int64_t x = static_cast<std::int64_t>(localCoord.X) + offsetX;
            const std::int64_t y = static_cast<std::int64_t>(localCoord.Y) + offsetY;
            if (x < std::numeric_limits<std::int32_t>::min() || x > std::numeric_limits<std::int32_t>::max() ||
                y < std::numeric_limits<std::int32_t>::min() || y > std::numeric_limits<std::int32_t>::max())
            {
                return;
            }
            const auto it = m_chunks.find({static_cast<std::int32_t>(x), static_cast<std::int32_t>(y)});
            if (it == m_chunks.end())
            {
                return;
            }
            const FHeightEdges& neighbor = it->second.EdgeHeights;
            switch (side)
            {
            case ESide::North: chunk.EdgeHeights.NorthMeters = neighbor.SouthMeters; break;
            case ESide::East: chunk.EdgeHeights.EastMeters = neighbor.WestMeters; break;
            case ESide::South: chunk.EdgeHeights.SouthMeters = neighbor.NorthMeters; break;
            case ESide::West: chunk.EdgeHeights.WestMeters = neighbor.EastMeters; break;
            }
        }

        FDistrictMapConfig m_config;
        std::unordered_map<FDistrictChunkCoord, FDistrictChunk, FGridCoordHash> m_chunks;
    };
}
