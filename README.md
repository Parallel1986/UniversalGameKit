# UniversalGameKit
Base kit for creating transport games

## UGK 0.1.0 — каркас C++ плагина для Unreal Engine

Целевая версия — **UE 5.9**. Сборка плагина в редакторе (Development Editor Win64) и тест `UGK.Core.EntityId` подтверждены. [Решение и критерии проверки](AI/Decisions/ADR-0002-UE59.md).

Модуль `UGKCore` содержит переносимые типы `UGK::FEntityId` и `UGK::FSimulationClock`. Это исходники, а не готовые бинарные файлы; для SimulationClock добавлен автономный C++20-тест. Проверка нового типа в редакторе UE ещё ожидает запуска. Собственных ассетов и Blueprint-узлов нет.

- [Установка, сборка и тесты](Documentation/Installation.md)
- [Архитектура](AI/ARCHITECTURE.md) и [стиль кода](AI/CODING_STANDARDS.md)
- [Начать работу с проектом](AI/START_HERE.md)

```cpp
#include "UGK/EntityId.h"

constexpr UGK::FEntityId id(42);
static_assert(id.IsValid());
```

В репозитории находятся только переиспользуемые части. Не добавляйте сюда данные конкретных игр, журнал их разработки или закрытые примеры.
