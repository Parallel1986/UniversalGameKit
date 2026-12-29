#include "UGK/EntityId.h"
#include <cstdint>
#include <iostream>
#include <limits>
#include <type_traits>

using UGK::FEntityId;

static_assert(!FEntityId{}.IsValid());
static_assert(FEntityId(0) == FEntityId{});
static_assert(FEntityId(1).IsValid());
static_assert(FEntityId(1) != FEntityId(2));
static_assert(!std::is_convertible_v<std::uint64_t, FEntityId>);
static_assert(!std::is_convertible_v<FEntityId, std::uint64_t>);
static_assert(FEntityId(std::numeric_limits<std::uint64_t>::max()).GetValue()
    == std::numeric_limits<std::uint64_t>::max());

int main()
{
    for (std::uint64_t value = 1; value <= 100000; ++value)
    {
        const FEntityId id(value);
        if (!id.IsValid() || id.GetValue() != value || id == FEntityId(value - 1))
        {
            return 1;
        }
    }
    std::cout << "PASS: UGK::FEntityId (100000 values)\n";
    return 0;
}
