#include "UGK/EntityId.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FUGKEntityIdTest,
    "UGK.Core.EntityId",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FUGKEntityIdTest::RunTest(const FString& /*parameters*/)
{
    const UGK::FEntityId id(42);
    TestFalse(TEXT("Default ID is invalid"), UGK::FEntityId{}.IsValid());
    TestTrue(TEXT("Non-zero ID is valid"), id.IsValid());
    TestTrue(TEXT("Value survives round trip"), UGK::FEntityId(id.GetValue()) == id);
    TestTrue(TEXT("Distinct values differ"), id != UGK::FEntityId(43));
    return true;
}
#endif
