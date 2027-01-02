#include "UGK/MapGraph.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FUGKGraphPathTest,
    "UGK.Graph.ShortestPathByCost",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FUGKGraphPathTest::RunTest(const FString& /*parameters*/)
{
    UGK::FGraphNodeIdAllocator ids;
    const auto start = ids.Allocate();
    const auto middle = ids.Allocate();
    const auto goal = ids.Allocate();
    TestTrue(TEXT("Graph node IDs allocate"), start.has_value() && middle.has_value() && goal.has_value());
    if (!start || !middle || !goal)
    {
        return false;
    }

    UGK::FGraph graph(true);
    TestTrue(TEXT("Add start"), graph.AddNode(*start));
    TestTrue(TEXT("Add middle"), graph.AddNode(*middle));
    TestTrue(TEXT("Add goal"), graph.AddNode(*goal));
    TestTrue(TEXT("Add first edge"), graph.AddEdge(*start, *middle, 5.0));
    TestTrue(TEXT("Add second edge"), graph.AddEdge(*middle, *goal, 2.0));
    TestTrue(TEXT("Add slower direct edge"), graph.AddEdge(*start, *goal, 10.0));

    const auto path = graph.FindShortestPath(*start, *goal);
    TestTrue(TEXT("Path exists"), path.has_value());
    if (path)
    {
        TestEqual(TEXT("Path uses two edges"), static_cast<int32>(path->Nodes.size()), 3);
        TestEqual(TEXT("Path cost is the minimum"), path->TotalCost, 7.0);
    }
    TestFalse(TEXT("Directed path is not reversible"), graph.FindShortestPath(*goal, *start).has_value());
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FUGKMapLinkTest,
    "UGK.World.GlobalAndDistrictChunkLink",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FUGKMapLinkTest::RunTest(const FString& /*parameters*/)
{
    const UGK::FEntityId regionId(500);
    UGK::FGlobalMap global({100.0, 77});
    UGK::FGlobalMapCell center;
    center.Coord = {10, 20};
    center.ElevationMeters = 42.0;
    center.TerrainType = 3;
    center.RegionId = regionId;
    center.EdgeHeights = {41.0, 42.0, 43.0, 40.0};
    TestTrue(TEXT("Add center cell"), global.AddCell(center));

    UGK::FGlobalMapCell north;
    north.Coord = {10, 21};
    north.ElevationMeters = 48.0;
    north.TerrainType = 4;
    north.RegionId = regionId;
    north.EdgeHeights = {49.0, 48.0, 999.0, 47.0};
    TestTrue(TEXT("Add north cell"), global.AddCell(north));
    TestTrue(TEXT("Bind generated landscape"), global.BindLandscape({10, 20}, {9001, 123456}));

    UGK::FDistrictMap district({regionId, {10, 20}, 100.0});
    TestTrue(TEXT("Create center chunk"), district.AddChunkFromGlobal(global, {0, 0}));
    const UGK::FDistrictChunk* centerChunk = district.FindChunk({0, 0});
    TestNotNull(TEXT("Center chunk exists"), centerChunk);
    if (centerChunk != nullptr)
    {
        TestTrue(TEXT("Center coordinate maps to center global cell"), centerChunk->GlobalCellCoord == (UGK::FGlobalCellCoord{10, 20}));
        TestEqual(TEXT("Landscape link is copied"), centerChunk->Landscape.PatchId, std::uint64_t(9001));
    }

    TestTrue(TEXT("Create north chunk"), district.AddChunkFromGlobal(global, {0, 1}, {9002, 234567}));
    const UGK::FDistrictChunk* northChunk = district.FindChunk({0, 1});
    centerChunk = district.FindChunk({0, 0});
    TestNotNull(TEXT("North chunk exists"), northChunk);
    if (northChunk != nullptr && centerChunk != nullptr)
    {
        TestTrue(TEXT("North coordinate maps to next global cell"), northChunk->GlobalCellCoord == (UGK::FGlobalCellCoord{10, 21}));
        TestEqual(TEXT("Existing neighbor owns shared edge"), northChunk->EdgeHeights.SouthMeters, centerChunk->EdgeHeights.NorthMeters);
        TestEqual(TEXT("Generated landscape link is retained"), northChunk->Landscape.PatchId, std::uint64_t(9002));
    }
    TestFalse(TEXT("Duplicate chunk is rejected"), district.AddChunkFromGlobal(global, {0, 1}));
    return true;
}
#endif
