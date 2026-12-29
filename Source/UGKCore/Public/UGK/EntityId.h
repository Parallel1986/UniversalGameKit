#pragma once

#include <cstdint>

namespace UGK
{
    // Value type only. The caller assigns IDs and guarantees uniqueness.
    class FEntityId final
    {
    public:
        constexpr FEntityId() noexcept = default;

        explicit constexpr FEntityId(std::uint64_t value) noexcept
            : m_value(value)
        {
        }

        [[nodiscard]] constexpr bool IsValid() const noexcept
        {
            return m_value != 0;
        }

        [[nodiscard]] constexpr std::uint64_t GetValue() const noexcept
        {
            return m_value;
        }

        constexpr bool operator==(const FEntityId&) const noexcept = default;

    private:
        std::uint64_t m_value = 0;
    };
}
