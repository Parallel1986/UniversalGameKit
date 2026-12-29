# UniversalGameKit
Base kit for creating transport games

## UGK 0.1.0 — каркас C++ плагина для Unreal Engine 5.6

Модуль `UGKCore` и первый автономный тип `UGK::FEntityId`. Это исходники, а не готовые бинарные файлы. Собственных ассетов и Blueprint-узлов в этой версии нет.

- [Установка, сборка и тесты](Documentation/Installation.md)
- [Архитектура](AI/ARCHITECTURE.md) и [стиль кода](AI/CODING_STANDARDS.md)
- [Начать работу с проектом](AI/START_HERE.md)

```cpp
#include "UGK/EntityId.h"

constexpr UGK::FEntityId id(42);
static_assert(id.IsValid());
```

В репозитории находятся только переиспользуемые части. Не добавляйте сюда данные конкретных игр, журнал их разработки или закрытые примеры.
