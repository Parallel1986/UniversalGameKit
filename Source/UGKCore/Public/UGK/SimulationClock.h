#pragma once

#include <cmath>
#include <cstdint>
#include <limits>

namespace UGK
{
    // Frame-independent accumulator for fixed simulation intervals.
    class FSimulationClock final
    {
    public:
        explicit FSimulationClock(double stepIntervalSeconds) noexcept
            : m_stepIntervalSeconds(stepIntervalSeconds)
            , m_isValid(std::isfinite(stepIntervalSeconds) && stepIntervalSeconds > 0.0)
        {
        }

        [[nodiscard]] bool IsValid() const noexcept
        {
            return m_isValid;
        }

        // Advances by real elapsed seconds, scaled into simulation seconds.
        // On failure, neither the clock state nor outCompletedSteps is changed.
        [[nodiscard]] bool TryAdvance(
            double realDeltaSeconds,
            std::uint64_t& outCompletedSteps) noexcept
        {
            if (!m_isValid || !std::isfinite(realDeltaSeconds) || realDeltaSeconds < 0.0)
            {
                return false;
            }

            if (m_isPaused || realDeltaSeconds == 0.0 || m_timeScale == 0.0)
            {
                outCompletedSteps = 0;
                return true;
            }

            const double scaledDeltaSeconds = realDeltaSeconds * m_timeScale;
            if (!std::isfinite(scaledDeltaSeconds))
            {
                return false;
            }

            const double accumulatedSeconds = m_remainderSeconds + scaledDeltaSeconds;
            if (!std::isfinite(accumulatedSeconds))
            {
                return false;
            }

            const double remainderSeconds = std::fmod(accumulatedSeconds, m_stepIntervalSeconds);
            const double completedStepsAsDouble = std::floor(
                (accumulatedSeconds - remainderSeconds) / m_stepIntervalSeconds);
            const double uint64LimitAsDouble = static_cast<double>(
                std::numeric_limits<std::uint64_t>::max());

            if (!std::isfinite(remainderSeconds)
                || !std::isfinite(completedStepsAsDouble)
                || completedStepsAsDouble < 0.0
                || completedStepsAsDouble >= uint64LimitAsDouble)
            {
                return false;
            }

            const auto completedSteps = static_cast<std::uint64_t>(completedStepsAsDouble);
            m_remainderSeconds = remainderSeconds;
            outCompletedSteps = completedSteps;
            return true;
        }

        [[nodiscard]] bool SetTimeScale(double timeScale) noexcept
        {
            if (!m_isValid || !std::isfinite(timeScale) || timeScale < 0.0)
            {
                return false;
            }

            m_timeScale = timeScale;
            return true;
        }

        void SetPaused(bool isPaused) noexcept
        {
            m_isPaused = isPaused;
        }

        [[nodiscard]] double GetStepIntervalSeconds() const noexcept
        {
            return m_stepIntervalSeconds;
        }

        [[nodiscard]] double GetRemainderSeconds() const noexcept
        {
            return m_remainderSeconds;
        }

        [[nodiscard]] double GetTimeScale() const noexcept
        {
            return m_timeScale;
        }

        [[nodiscard]] bool IsPaused() const noexcept
        {
            return m_isPaused;
        }

    private:
        double m_stepIntervalSeconds = 0.0;
        double m_remainderSeconds = 0.0;
        double m_timeScale = 1.0;
        bool m_isPaused = false;
        bool m_isValid = false;
    };
}
