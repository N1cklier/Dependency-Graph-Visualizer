# Dependency Graph Visualizer

**Автор:** Марюнин Никита Викторович  

## Общее описание

Разработан инструмент визуализации графа зависимостей для менеджера пакетов. Особенность проекта - самостоятельная реализация анализа зависимостей без использования готовых менеджеров пакетов или библиотек.

CLI-приложение анализирует зависимости пакетов .NET (NuGet) и строит полный граф зависимостей с учетом транзитивности, фильтрации и обработки циклических зависимостей.

## Функции и настройки

### Реализованные функции

- **Загрузка конфигурации** из INI-файла
- **Валидация параметров** с обработкой ошибок
- **Преобразование типов** данных (string, int, bool)
- **Получение зависимостей** из NuGet репозитория
- **Парсинг .nuspec файлов** в формате XML
- **Два режима работы** - реальный и тестовый
- **Построение графа зависимостей** алгоритмом BFS с рекурсией
- **Фильтрация пакетов** по подстроке
- **Обработка циклических зависимостей**
- **Ограничение глубины анализа**
- **Визуализация древовидной структуры** графа

### Настраиваемые параметры (*.ini)

**Обязательные параметры:**
- `package_name` (string) - Имя анализируемого пакета
- `repository_url` (string) - URL репозитория NuGet
- `test_mode` (boolean) - Режим работы с тестовыми данными (true/false)
- `version` (string) - Версия пакета
- `max_depth` (integer) - Максимальная глубина анализа зависимостей
- `filter` (string) - Подстрока для фильтрации пакетов

### Обработка ошибок

Программа обрабатывает следующие ошибки:
- Отсутствие конфигурационного файла
- Неверный формат INI-файла
- Отсутствующие обязательные параметры
- Некорректные типы данных
- Пустые значения параметров
- Невалидные URL адреса репозиториев
- Ошибки сети при загрузке зависимостей
- Отсутствие интернет-соединения
- Циклические зависимости

## Сборка проекта и запуск

### Через run.bat (рекомендуется для пользователей)

run.bat

### Ручная сборка (для разработчиков)

```bash
g++ -static -static-libgcc -static-libstdc++ -o build/DepViz.exe src/DepViz.cpp
```

### Запуск из VS Code

- **Ctrl+Alt+N** - сборка и запуск через Code Runner
- **Ctrl+Shift+B** - сборка через задачи VS Code

## Примеры использования

### Конфигурационные файлы

**examples/config.ini (тестовый режим):**
```ini
package_name = A
repository_url = https://api.nuget.org/v3/index.json
test_mode = true
version = 1.0
max_depth = 5
filter = E
```
**Вывод:**
```text
Enter configuration file name (e.g., ../examples/config.ini): ../examples/config.ini

=== Parameter Validation ===
+ Package name: A
+ Repository URL: https://api.nuget.org/v3/index.json
+ Test mode: enabled
+ Package version: 1.0
+ Max depth: 5
+ Filter: E
+ All parameters are valid

=== Building Dependency Graph ===
Starting BFS traversal from: A v1.0
Max depth: 5
Filter: skipping packages containing 'E'

  [FILTERED] E (contains 'E')
  [FILTERED] E (contains 'E')
  [FILTERED] E (contains 'E')
  [FILTERED] E (contains 'E')

=== Dependency Graph for A ===
Total packages in graph: 9

Graph structure:
================

A v1.0 [ROOT]
  -> B v1.0
    -> D v1.0
      -> G v1.0
        -> I v1.0
          -> J v1.0
  -> C v1.0
    -> F v1.0
      -> H v1.0

================

Для продолжения нажмите любую клавишу . . . 
```

**examples/configReal.ini (реальный режим):**
```ini
package_name = Microsoft.Extensions.Logging
repository_url = https://api.nuget.org/v3/index.json
test_mode = false
version = 10.0.0-rc.2.25502.107
max_depth = 5
filter = Microsoft
```
**Вывод:**
```text
Enter configuration file name (e.g., ../examples/config.ini): ../examples/configReal.ini

=== Parameter Validation ===
+ Package name: Microsoft.Extensions.Logging
+ Repository URL: https://api.nuget.org/v3/index.json
+ Test mode: disabled
+ Package version: 10.0.0-rc.2.25502.107
+ Max depth: 5
+ Filter: Microsoft
+ All parameters are valid

=== Building Dependency Graph ===
Starting BFS traversal from: Microsoft.Extensions.Logging v10.0.0-rc.2.25502.107
Max depth: 5
Filter: skipping packages containing 'Microsoft'

Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/microsoft.extensions.logging/10.0.0-rc.2.25502.107/microsoft.extensions.logging.nuspec
OK! Package downloaded successfully - found 6 dependencies
  [FILTERED] Microsoft.Bcl.AsyncInterfaces (contains 'Microsoft')
  [FILTERED] Microsoft.Extensions.DependencyInjection (contains 'Microsoft')
  [FILTERED] Microsoft.Extensions.Logging.Abstractions (contains 'Microsoft')
  [FILTERED] Microsoft.Extensions.Options (contains 'Microsoft')
Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/system.diagnostics.diagnosticsource/10.0.0-rc.2.25502.107/system.diagnostics.diagnosticsource.nuspec
OK! Package downloaded successfully - found 2 dependencies
Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/system.memory/4.6.3/system.memory.nuspec
OK! Package downloaded successfully - found 3 dependencies
Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/system.buffers/4.6.1/system.buffers.nuspec
OK! Package downloaded successfully - no dependencies found
Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/system.numerics.vectors/4.6.1/system.numerics.vectors.nuspec
OK! Package downloaded successfully - no dependencies found
Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/system.runtime.compilerservices.unsafe/6.1.2/system.runtime.compilerservices.unsafe.nuspec
OK! Package downloaded successfully - no dependencies found
  [CYCLE DETECTED] System.Runtime.CompilerServices.Unsafe v6.1.2
Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/system.valuetuple/4.6.1/system.valuetuple.nuspec
OK! Package downloaded successfully - no dependencies found
Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/microsoft.extensions.logging/10.0.0-rc.2.25502.107/microsoft.extensions.logging.nuspec
OK! Package downloaded successfully - found 6 dependencies
  [FILTERED] Microsoft.Bcl.AsyncInterfaces (contains 'Microsoft')
  [FILTERED] Microsoft.Extensions.DependencyInjection (contains 'Microsoft')
  [FILTERED] Microsoft.Extensions.Logging.Abstractions (contains 'Microsoft')
  [FILTERED] Microsoft.Extensions.Options (contains 'Microsoft')
Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/system.diagnostics.diagnosticsource/10.0.0-rc.2.25502.107/system.diagnostics.diagnosticsource.nuspec
OK! Package downloaded successfully - found 2 dependencies
Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/system.memory/4.6.3/system.memory.nuspec
OK! Package downloaded successfully - found 3 dependencies
Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/system.buffers/4.6.1/system.buffers.nuspec
OK! Package downloaded successfully - no dependencies found
Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/system.numerics.vectors/4.6.1/system.numerics.vectors.nuspec
OK! Package downloaded successfully - no dependencies found
Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/system.runtime.compilerservices.unsafe/6.1.2/system.runtime.compilerservices.unsafe.nuspec
OK! Package downloaded successfully - no dependencies found
  [CYCLE DETECTED] System.Runtime.CompilerServices.Unsafe v6.1.2
Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/system.valuetuple/4.6.1/system.valuetuple.nuspec
OK! Package downloaded successfully - no dependencies found

=== Dependency Graph for Microsoft.Extensions.Logging ===
Total packages in graph: 7

Graph structure:
================

Microsoft.Extensions.Logging v10.0.0-rc.2.25502.107 [ROOT]
  -> System.Diagnostics.DiagnosticSource v10.0.0-rc.2.25502.107
    -> System.Memory v4.6.3
      -> System.Buffers v4.6.1
      -> System.Numerics.Vectors v4.6.1
      -> System.Runtime.CompilerServices.Unsafe v6.1.2
  -> System.ValueTuple v4.6.1

================

Press any key to continue . . .
```

**examples/configError.ini (демонстрация ошибок):**
```ini
package_name = Microsoft.Extensions.Logging
repository_url = https://
test_mode = false
version = 10.0.0-rc.2.25502.107
max_depth = f
```
**Вывод:**
```text
=== Parameter Validation ===
+ Package name: Microsoft.Extensions.Logging
+ Repository URL: https://
Error: Invalid repository URL: must be a valid http/https URL with domain
Error: Configuration contains errors. Fix config file and try again.
Press any key to continue . . .
```
