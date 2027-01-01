# Установка и проверка UGK 0.1.0

## Проверенная конфигурация

Сборка и тест `UGK.Core.EntityId` подтверждены для ревизии `9c6d9d4`:

| Компонент | Значение |
|---|---|
| Unreal Engine | 5.9.0-61469031+++UE5+Release-5.9 |
| Конфигурация | Development Editor Win64 |
| ОС | Windows 10 Pro 22H2 build 19045.6456 |
| Visual Studio | Community 2026 18.13.2, MSVC 14.50 |
| Windows SDK | 10.0.26100.9457 |
| Тест | `UGK.Core.EntityId` — `Success`, 1 тест |

Полный набор компонентов Visual Studio: [VS2026-18.13.2.vsconfig](VS2026-18.13.2.vsconfig).

## Перед сборкой на Windows

Цель — UE 5.9.x. Используйте VS 2022 версии 17.14+ либо совместимую VS 2026, рабочую нагрузку «Разработка игр на C++» и Windows SDK 10.0.22621.0 или новее. Для VS 2022 ориентир — MSVC 14.44.35211. Подробности и версии инструментов: [требования Epic](https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-visual-studio-development-environment-for-cplusplus-projects-in-unreal-engine?application_version=5.9).

Начните с чистого проекта. Не переносите `Binaries` или `Intermediate` из другого движка. Инструменты ИИ для сборки и теста не требуются.

## Подключение к тестовому проекту

1. Используйте тестовый C++ проект UE 5.9, который уже собирается без плагина. Закройте редактор. Сохраните исходное состояние в Git.
2. Корень этого репозитория должен оказаться в `Plugins/UniversalGameKit` рядом с каталогом `Source` проекта. Проверьте путь `Plugins/UniversalGameKit/UniversalGameKit.uplugin` относительно `.uproject`. Не добавляйте лишний вложенный каталог. Достаточно дескриптора и папки `Source`, если используете копию.
3. В массив `Plugins` файла `.uproject` добавьте объект `{"Name":"UniversalGameKit","Enabled":true}`. Сохраните имеющиеся плагины и не дублируйте запись. Если массива ещё нет, создайте его на верхнем уровне.
4. Только если игра подключает заголовки UGK: в конструкторе игрового `.Build.cs` добавьте `PrivateDependencyModuleNames.Add("UGKCore");` для использования в `.cpp` или `PublicDependencyModuleNames.Add("UGKCore");` при экспорте в публичном заголовке. Не добавляйте оба варианта.
5. Пересоздайте файлы проекта Visual Studio через контекстное меню `.uproject`. Выберите **Development Editor / Win64** и соберите цель редактора проекта. Не пытайтесь собрать `.uplugin` как отдельную программу.
6. Откройте редактор, проверьте включение Universal Game Kit. В консоли редактора запустите `Automation RunTests UGK.Core.EntityId` и `Automation RunTests UGK.Core.SimulationClock`. Для каждого ожидается один обнаруженный и успешно пройденный тест. Если тест не найден, проверьте загрузку модуля и наличие `WITH_DEV_AUTOMATION_TESTS` в сборке. Отсутствие теста не считается успехом.

## Автономная проверка без UE

Из корня UGK в Developer Command Prompt for VS 2022:

```bat
if not exist build mkdir build
cl /nologo /std:c++20 /EHsc /W4 /ISource\UGKCore\Public Tests\EntityIdTest.cpp /Fo:build\EntityIdTest.obj /Fe:build\EntityIdTest.exe
build\EntityIdTest.exe
```

В Linux с GCC 11+:

```sh
mkdir -p build
g++ -std=c++20 -Wall -Wextra -Werror -pedantic -ISource/UGKCore/Public Tests/EntityIdTest.cpp -o build/EntityIdTest
./build/EntityIdTest
```

Ожидается `PASS: UGK::FEntityId (100000 values)`. Проверяет только автономный заголовок, не сборку или загрузку модуля в Unreal Engine.

## После первой проверки

Если встраиваете отдельный репозиторий в проект под Git, используйте submodule с фиксацией проверенного коммита вместо случайного вложенного репозитория. Не вносите изменения в две копии одновременно. Для отката сначала уберите подключение заголовков, зависимость и запись в `.uproject`, затем уберите копию плагина и пересоберите проект.

## Проверка FSimulationClock

`UGK::FSimulationClock` — переносимый C++20-тип; он не зависит от `UWorld` и не обновляется автоматически по кадрам. Передавайте ему elapsed time в секундах вызовом `TryAdvance`. Метод сообщает количество завершённых шагов, а неполный интервал остаётся внутри часов. Масштаб применяется к новым delta; пауза и смена масштаба не сбрасывают остаток.

Некорректные значения и арифметическое переполнение приводят к `false`; состояние часов и выходное число шагов остаются без изменений. Интервал должен быть конечным и строго больше нуля; delta и масштаб — конечными и не меньше нуля. Объект с неверным интервалом можно проверить через `IsValid()`. Дробные вычисления используют `double` без скрытого epsilon, поэтому тесты точных границ строятся на двоично представимых значениях.

Автономная сборка и запуск теста из корня репозитория:

```sh
g++ -std=c++20 -Wall -Wextra -Werror -pedantic \
    -ISource/UGKCore/Public Tests/SimulationClockTest.cpp \
    -o /tmp/UGKSimulationClockTest
/tmp/UGKSimulationClockTest
```

Для проверки интеграции плагина в редакторе UE 5.9 запустите в консоли:

```text
Automation RunTests UGK.Core.SimulationClock
Automation RunTests UGK.Core.EntityId
```

Ожидается по одному обнаруженному и успешно пройденному тесту. Автономный тест не заменяет проверку сборки плагина и Automation-тестов в UE. Точный объём этапа и инварианты описаны в [UGK-001](../AI/Tasks/UGK-001-SimulationClock.md).

## Результат UE Automation для UGK-001

В Unreal Engine 5.9.0 (Development Editor Win64) проверены оба теста:

| Команда | Результат |
|---|---|
| `Automation RunTests UGK.Core.SimulationClock` | Найден 1 тест, `Success` |
| `Automation RunTests UGK.Core.EntityId` | Найден 1 тест, `Success` |

В логе EntityId также встречаются предупреждения MetaSound о регистрации тегов других automation-тестов. Запуск UGK прошёл успешно: фильтр обнаружил один тест `UGK.Core.EntityId`, он завершился `Success`. Эти предупреждения не являются ошибками UGK-тестов.
