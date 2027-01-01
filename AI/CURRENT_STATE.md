# Состояние 0.1.0

База первого патча: `985f395fcf5852e6b998e0a6bda90162d8ee9e7c`. Это не указатель на последнюю версию. Текущую ревизию определять через Git.

- Подготовлены дескриптор, модуль UGKCore, заголовок FEntityId и два тестовых сценария. Запуск — по [инструкции](../Documentation/Installation.md).
- Для ревизии `a5c0c2e` проверен заголовок `FEntityId` с GCC 14.2, C++20, 100 000 значений. Это не тест движка.
- Для ревизии `9c6d9d4314ee1ed7c612b62e61f8a82c5a966864` подтверждена сборка в Unreal Engine 5.9.0-61469031+++UE5+Release-5.9: Development Editor Win64, Windows 10 Pro 22H2 build 19045.6456, Visual Studio Community 2026 18.13.2 (MSVC 14.50, компонент `Microsoft.VisualStudio.Component.VC.Tools.x86.x64`), Windows 11 SDK 10.0.26100.9457. Тест `UGK.Core.EntityId`: результат `Success`, найден и пройден 1 тест.
- [Цель интеграции — UE 5.9](Decisions/ADR-0002-UE59.md). Проверка на Windows выполнена; необязательные редакторские расширения отдельно не проверялись. Полная конфигурация компонентов Visual Studio — в [VS2026-18.13.2.vsconfig](../Documentation/VS2026-18.13.2.vsconfig).
- Для `UGK::FSimulationClock` автономный тест проходит под GCC C++20; в Unreal Engine 5.9 успешно выполнены Automation-тесты `UGK.Core.SimulationClock` и `UGK.Core.EntityId` (по одному обнаруженному и пройденному тесту). Критерии, результаты и границы этапа: [UGK-001](Tasks/UGK-001-SimulationClock.md).
- Не добавлять политику конкретного приложения в библиотеку.
