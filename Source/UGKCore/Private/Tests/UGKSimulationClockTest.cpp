#include "UGK/SimulationClock.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"

#include <limits>

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FUGKSimulationClockTest,
    "UGK.Core.SimulationClock",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FUGKSimulationClockTest::RunTest(const FString& /*parameters*/)
{
    UGK::FSimulationClock clock(0.5);
    std::uint64_t completedSteps = 99;

    TestTrue(TEXT("Valid interval creates a usable clock"), clock.IsValid());
    TestTrue(TEXT("Partial delta advances"), clock.TryAdvance(0.125, completedSteps));
    TestTrue(TEXT("Partial delta completes no step"), completedSteps == 0);
    TestTrue(TEXT("Partial delta is retained"), clock.GetRemainderSeconds() == 0.125);

    TestTrue(TEXT("Remaining delta advances"), clock.TryAdvance(0.375, completedSteps));
    TestTrue(TEXT("Exact interval completes one step"), completedSteps == 1);
    TestTrue(TEXT("Exact interval clears remainder"), clock.GetRemainderSeconds() == 0.0);

    TestTrue(TEXT("Scale can be changed"), clock.SetTimeScale(2.0));
    TestTrue(TEXT("Pause remainder setup advances"), clock.TryAdvance(0.125, completedSteps));
    TestTrue(TEXT("Scaled delta is accumulated"), clock.GetRemainderSeconds() == 0.25);
    clock.SetPaused(true);
    TestTrue(TEXT("Paused time is ignored"), clock.TryAdvance(1.0, completedSteps));
    TestTrue(TEXT("Paused clock completes no step"), completedSteps == 0);
    TestTrue(TEXT("Pause preserves remainder"), clock.GetRemainderSeconds() == 0.25);

    clock.SetPaused(false);
    TestTrue(TEXT("Invalid negative delta is rejected"), !clock.TryAdvance(-1.0, completedSteps));
    TestTrue(TEXT("Invalid scale is rejected"), !clock.SetTimeScale(
        std::numeric_limits<double>::infinity()));

    UGK::FSimulationClock invalidClock(0.0);
    TestFalse(TEXT("Zero interval creates an invalid clock"), invalidClock.IsValid());
    return true;
}
#endif
