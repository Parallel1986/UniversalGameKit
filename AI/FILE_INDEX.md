# Индекс файлов

- [Дескриптор](../UniversalGameKit.uplugin), [зависимости модуля](../Source/UGKCore/UGKCore.Build.cs), [регистрация](../Source/UGKCore/Private/UGKCoreModule.cpp).
- Публичные типы: [EntityId](../Source/UGKCore/Public/UGK/EntityId.h), [SimulationClock](../Source/UGKCore/Public/UGK/SimulationClock.h), [графы и карты](../Source/UGKCore/Public/UGK/MapGraph.h).
- [Документация по графам и картам](../Documentation/GraphAndMaps.md); [автономные тесты](../Tests/MapGraphTest.cpp), UE Automation: [тесты графов и карт](../Source/UGKCore/Private/Tests/UGKMapGraphTest.cpp).
- Автономные тесты: [EntityId](../Tests/EntityIdTest.cpp), [SimulationClock](../Tests/SimulationClockTest.cpp); UE Automation: [EntityId](../Source/UGKCore/Private/Tests/UGKEntityIdTest.cpp), [SimulationClock](../Source/UGKCore/Private/Tests/UGKSimulationClockTest.cpp).
- [Установка](../Documentation/Installation.md), [конфигурация Visual Studio проверенной сборки](../Documentation/VS2026-18.13.2.vsconfig), [принятые решения](Decisions/ADR-0001-Core.md).
- Шаблоны: [тип](../Templates/ValueType.h.in), [тест](../Templates/NativeTest.cpp.in), [карточка задачи](../Templates/Task.md). Файлы `.in` не участвуют в сборке.
- [ADR-0002: цель интеграции UE 5.9 и критерии проверки](Decisions/ADR-0002-UE59.md). [UGK-001: симуляционные часы и критерии приёмки](Tasks/UGK-001-SimulationClock.md).
