#include "UGK/SimulationClock.h"

#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>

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

    void TestConstructionAndBasicAdvancement(int& failures)
    {
        UGK::FSimulationClock clock(0.5);
        Expect(clock.IsValid(), "positive finite interval is valid", failures);
        Expect(clock.GetStepIntervalSeconds() == 0.5, "interval is retained", failures);

        std::uint64_t completedSteps = 99;
        Expect(clock.TryAdvance(0.125, completedSteps), "partial interval advances", failures);
        Expect(completedSteps == 0, "partial interval completes no steps", failures);
        Expect(clock.GetRemainderSeconds() == 0.125, "partial time is retained", failures);

        Expect(clock.TryAdvance(0.375, completedSteps), "remaining interval advances", failures);
        Expect(completedSteps == 1, "exact interval completes one step", failures);
        Expect(clock.GetRemainderSeconds() == 0.0, "exact interval leaves no remainder", failures);

        Expect(clock.TryAdvance(1.375, completedSteps), "multiple intervals advance", failures);
        Expect(completedSteps == 2, "multiple intervals report all whole steps", failures);
        Expect(clock.GetRemainderSeconds() == 0.375, "multiple intervals keep fractional remainder", failures);
    }

    void TestAccumulationPauseAndScale(int& failures)
    {
        UGK::FSimulationClock partitionedClock(0.5);
        std::uint64_t completedSteps = 0;
        for (int index = 0; index < 4; ++index)
        {
            Expect(partitionedClock.TryAdvance(0.125, completedSteps), "partitioned delta advances", failures);
        }
        Expect(completedSteps == 1, "small deltas combine into one step", failures);
        Expect(partitionedClock.GetRemainderSeconds() == 0.0, "partitioned deltas leave no remainder", failures);

        UGK::FSimulationClock pausedClock(0.5);
        Expect(pausedClock.TryAdvance(0.25, completedSteps), "time before pause advances", failures);
        pausedClock.SetPaused(true);
        Expect(pausedClock.IsPaused(), "pause state is set", failures);
        Expect(pausedClock.TryAdvance(4.0, completedSteps), "paused advance is accepted", failures);
        Expect(completedSteps == 0, "paused advance completes no steps", failures);
        Expect(pausedClock.GetRemainderSeconds() == 0.25, "pause preserves accumulated remainder", failures);
        pausedClock.SetPaused(false);
        Expect(pausedClock.TryAdvance(0.25, completedSteps), "time resumes after pause", failures);
        Expect(completedSteps == 1, "resumed time completes retained interval", failures);

        UGK::FSimulationClock scaledClock(0.5);
        Expect(scaledClock.SetTimeScale(2.0), "positive time scale is accepted", failures);
        Expect(scaledClock.TryAdvance(0.125, completedSteps), "scaled delta advances", failures);
        Expect(scaledClock.GetRemainderSeconds() == 0.25, "scale affects incoming delta", failures);
        Expect(scaledClock.SetTimeScale(0.5), "fractional time scale is accepted", failures);
        Expect(scaledClock.GetRemainderSeconds() == 0.25, "changing scale preserves remainder", failures);
        Expect(scaledClock.TryAdvance(0.5, completedSteps), "new scale applies to next delta", failures);
        Expect(completedSteps == 1, "scaled deltas complete expected step", failures);

        Expect(scaledClock.SetTimeScale(0.0), "zero time scale is accepted", failures);
        Expect(scaledClock.TryAdvance(10.0, completedSteps), "zero scale advance is accepted", failures);
        Expect(completedSteps == 0, "zero scale does not advance simulation", failures);
    }

    void TestInvalidInputsAndStrongGuarantee(int& failures)
    {
        const double infinity = std::numeric_limits<double>::infinity();
        const double nan = std::numeric_limits<double>::quiet_NaN();
        Expect(!UGK::FSimulationClock(0.0).IsValid(), "zero interval is invalid", failures);
        Expect(!UGK::FSimulationClock(-1.0).IsValid(), "negative interval is invalid", failures);
        Expect(!UGK::FSimulationClock(infinity).IsValid(), "infinite interval is invalid", failures);
        Expect(!UGK::FSimulationClock(nan).IsValid(), "NaN interval is invalid", failures);

        UGK::FSimulationClock clock(0.5);
        std::uint64_t completedSteps = 55;
        Expect(clock.TryAdvance(0.125, completedSteps), "valid baseline advance succeeds", failures);
        const double savedRemainder = clock.GetRemainderSeconds();

        for (const double invalidDelta : {-1.0, infinity, nan})
        {
            completedSteps = 55;
            Expect(!clock.TryAdvance(invalidDelta, completedSteps), "invalid delta is rejected", failures);
            Expect(completedSteps == 55, "failed advance leaves output unchanged", failures);
            Expect(clock.GetRemainderSeconds() == savedRemainder, "failed advance leaves remainder unchanged", failures);
        }

        for (const double invalidScale : {-1.0, infinity, nan})
        {
            Expect(!clock.SetTimeScale(invalidScale), "invalid time scale is rejected", failures);
            Expect(clock.GetTimeScale() == 1.0, "failed scale update leaves scale unchanged", failures);
        }

        Expect(clock.SetTimeScale(std::numeric_limits<double>::max()), "finite large scale is accepted", failures);
        completedSteps = 55;
        Expect(!clock.TryAdvance(2.0, completedSteps), "overflowing scaled delta is rejected", failures);
        Expect(completedSteps == 55, "overflow leaves output unchanged", failures);
        Expect(clock.GetRemainderSeconds() == savedRemainder, "overflow leaves remainder unchanged", failures);

        UGK::FSimulationClock tinyIntervalClock(1.0e-300);
        completedSteps = 55;
        Expect(!tinyIntervalClock.TryAdvance(1.0e20, completedSteps), "unrepresentable step count is rejected", failures);
        Expect(completedSteps == 55, "step-count overflow leaves output unchanged", failures);
        Expect(tinyIntervalClock.GetRemainderSeconds() == 0.0, "step-count overflow leaves state unchanged", failures);
    }
}

int main()
{
    int failures = 0;
    TestConstructionAndBasicAdvancement(failures);
    TestAccumulationPauseAndScale(failures);
    TestInvalidInputsAndStrongGuarantee(failures);

    if (failures != 0)
    {
        std::cerr << "FAILED: UGK::FSimulationClock (" << failures << " checks)\n";
        return 1;
    }

    std::cout << "PASS: UGK::FSimulationClock\n";
    return 0;
}
