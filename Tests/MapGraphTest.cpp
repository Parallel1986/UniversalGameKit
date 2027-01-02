#include "UGK/MapGraph.h"

#include <cmath>
#include <cstdint>
#include <iostream>

namespace
{
    void Expect(bool condition, const char* message, int& failures)
    {
        if (!condition)
        {
            std::cerr << "FAIL: " << message << '\n';
            ++failures;
        }
    }

    void TestGraph(int& failures)
    {
        UGK::FGraphNodeIdAllocator ids;
        const auto start = ids.Allocate();
        const auto middle = ids.Allocate();
        const auto goal = ids.Allocate();
        Expect(start && middle && goal, "graph IDs allocate", failures);
        if (!start || !middle || !goal)
        {
            return;
        }

        UGK::FGraph graph(true);
        Expect(graph.AddNode(*start), "add start node", failures);
        Expect(graph.AddNode(*middle), "add middle node", failures);
        Expect(graph.AddNode(*goal), "add goal node", failures);
        Expect(graph.AddEdge(*start, *middle, 5.0), "add first edge", failures);
        Expect(graph.AddEdge(*middle, *goal, 2.0), "add second edge", failures);
        Expect(graph.AddEdge(*start, *goal, 10.0), "add slower direct edge", failures);
        const auto path = graph.FindShortestPath(*start, *goal);
        Expect(path.has_value(), "shortest path exists", failures);
        if (path)
        {
            Expect(path->Nodes.size() == 3, "shortest path contains expected nodes", failures);
            Expect(std::abs(path->TotalCost - 7.0) < 1e-9, "shortest path minimizes cost", failures);
        }
        Expect(!graph.FindShortestPath(*goal, *start), "directed path is not reversible", failures);
        Expect(graph.RemoveNode(*middle), "remove node", failures);
        Expect(!graph.ContainsNode(*middle), "removed node is absent", failures);

        UGK::FGraph anotherMode(false);
        Expect(anotherMode.AddNode(*start), "shared multimodal node ID is accepted in another graph", failures);
    }

    void TestMaps(int& failures)
    {
        const UGK::FEntityId regionId(500);
        UGK::FGlobalMap global({100.0, 77});
        UGK::FGlobalMapCell center;
        center.Coord = {10, 20};
        center.ElevationMeters = 42.0;
        center.TerrainType = 3;
        center.RegionId = regionId;
        center.EdgeHeights = {41.0, 42.0, 43.0, 40.0};
        Expect(global.AddCell(center), "add center global cell", failures);

        UGK::FGlobalMapCell north;
        north.Coord = {10, 21};
        north.ElevationMeters = 48.0;
        north.TerrainType = 4;
        north.RegionId = regionId;
        north.EdgeHeights = {49.0, 48.0, 999.0, 47.0};
        Expect(global.AddCell(north), "add north global cell", failures);
        Expect(global.BindLandscape({10, 20}, {9001, 123456}), "bind generated landscape", failures);

        UGK::FDistrictMap district({regionId, {10, 20}, 100.0});
        Expect(district.AddChunkFromGlobal(global, {0, 0}), "create center district chunk", failures);
        const UGK::FDistrictChunk* centerChunk = district.FindChunk({0, 0});
        Expect(centerChunk != nullptr, "center chunk exists", failures);
        if (centerChunk)
        {
            Expect(centerChunk->GlobalCellCoord == (UGK::FGlobalCellCoord{10, 20}), "local origin maps to center cell", failures);
            Expect(centerChunk->Landscape.PatchId == 9001, "global landscape link copied", failures);
        }

        Expect(district.AddChunkFromGlobal(global, {0, 1}, {9002, 234567}), "create north district chunk", failures);
        centerChunk = district.FindChunk({0, 0});
        const UGK::FDistrictChunk* northChunk = district.FindChunk({0, 1});
        Expect(northChunk != nullptr, "north chunk exists", failures);
        if (centerChunk && northChunk)
        {
            Expect(northChunk->GlobalCellCoord == (UGK::FGlobalCellCoord{10, 21}), "north local coord maps to north global cell", failures);
            Expect(northChunk->EdgeHeights.SouthMeters == centerChunk->EdgeHeights.NorthMeters, "existing neighbor owns shared edge", failures);
            Expect(northChunk->Landscape.PatchId == 9002, "generated district landscape link retained", failures);
        }
        Expect(!district.AddChunkFromGlobal(global, {0, 1}), "duplicate chunk rejected", failures);
        Expect(!district.AddChunkFromGlobal(global, {5, 5}), "missing global cell rejected", failures);
        UGK::FDistrictMap wrongSize({regionId, {10, 20}, 50.0});
        Expect(!wrongSize.AddChunkFromGlobal(global, {0, 0}), "different chunk and cell sizes rejected", failures);
    }
}

int main()
{
    int failures = 0;
    TestGraph(failures);
    TestMaps(failures);
    if (failures != 0)
    {
        std::cerr << failures << " test(s) failed\n";
        return 1;
    }
    std::cout << "UGK map/graph tests passed\n";
    return 0;
}
