# Установка и проверка UGK 0.1.0

## Подключение к тестовому проекту

1. Используйте тестовый C++ проект UE 5.6, который уже собирается без плагина. Закройте редактор. Сохраните исходное состояние в Git.
2. Корень этого репозитория должен оказаться в `Plugins/UniversalGameKit` рядом с каталогом `Source` проекта. Проверьте путь `Plugins/UniversalGameKit/UniversalGameKit.uplugin` относительно `.uproject`. Не добавляйте лишний вложенный каталог. Достаточно дескриптора и папки `Source`, если используете копию.
3. В массив `Plugins` файла `.uproject` добавьте объект `{"Name":"UniversalGameKit","Enabled":true}`. Сохраните имеющиеся плагины и не дублируйте запись. Если массива ещё нет, создайте его на верхнем уровне.
4. Только если игра подключает заголовки UGK: в конструкторе игрового `.Build.cs` добавьте `PrivateDependencyModuleNames.Add("UGKCore");` для использования в `.cpp` или `PublicDependencyModuleNames.Add("UGKCore");` при экспорте в публичном заголовке. Не добавляйте оба варианта.
5. Пересоздайте файлы проекта Visual Studio через контекстное меню `.uproject`. Выберите **Development Editor / Win64** и соберите цель редактора проекта. Не пытайтесь собрать `.uplugin` как отдельную программу.
6. Откройте редактор, проверьте включение Universal Game Kit. В консоли редактора запустите `Automation RunTests UGK.Core.EntityId`. Ожидается один успешный тест. Если тест не найден, проверьте загрузку модуля и наличие `WITH_DEV_AUTOMATION_TESTS` в сборке. Отсутствие теста не считается успехом.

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
