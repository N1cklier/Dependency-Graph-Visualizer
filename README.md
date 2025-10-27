# Dependency Graph Visualizer

**Автор:** Марюнин Никита Викторович  

## Общее описание

Разработан инструмент визуализации графа зависимостей для менеджера пакетов. Особенность проекта - самостоятельная реализация анализа зависимостей без использования готовых менеджеров пакетов или библиотек.

CLI-приложение анализирует зависимости пакетов .NET (NuGet) и предоставляет информацию о прямых зависимостях заданного пакета.

## Функции и настройки

### Реализованные функции

- **Загрузка конфигурации** из INI-файла
- **Валидация параметров** с обработкой ошибок
- **Преобразование типов** данных (string, int, bool)
- **Получение зависимостей** из NuGet репозитория
- **Парсинг .nuspec файлов** в формате XML
- **Два режима работы** - реальный и тестовый
- **Вывод прямых зависимостей** заданного пакета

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
package_name = Microsoft.Extensions.DependencyInjection
repository_url = https://api.nuget.org/v3/index.json
test_mode = true
version = 10.0.0-rc.2.25502.107
max_depth = 5
filter = microsoft
```
**Вывод:**
```text
Enter configuration file name (e.g., ../examples/config.ini): ../examples/config.ini

=== Parameter Validation ===
+ Package name: Microsoft.Extensions.DependencyInjection
+ Repository URL: https://api.nuget.org/v3/index.json
+ Test mode: enabled
+ Package version: 10.0.0-rc.2.25502.107
+ Max depth: 5
+ Filter: microsoft


=== Dependency Analysis ===
Test mode: using test data

=== Direct Dependencies for Microsoft.Extensions.DependencyInjection v10.0.0-rc.2.25502.107 ===
-> Microsoft.Bcl.AsyncInterfaces v10.0.0-rc.2.25502.107
-> Microsoft.Extensions.DependencyInjection.Abstractions v10.0.0-rc.2.25502.107        
-> System.Threading.Tasks.Extensions v4.6.3
Total dependencies: 3
=====================================
Для продолжения нажмите любую клавишу . . .
```

**examples/configReal.ini (реальный режим):**
```ini
package_name = Microsoft.Extensions.Logging
repository_url = https://api.nuget.org/v3/index.json
test_mode = false
version = 10.0.0-rc.2.25502.107
max_depth = 5
filter = microsoft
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
+ Filter: microsoft
+ All parameters are valid

=== Dependency Analysis ===
Real mode: getting data from NuGet repository
Trying to download real data from NuGet...
URL: https://api.nuget.org/v3-flatcontainer/microsoft.extensions.logging/10.0.0-rc.2.25502.107/microsoft.extensions.logging.nuspec
OK! Package downloaded successfully - found 6 dependencies

=== Direct Dependencies for Microsoft.Extensions.Logging v10.0.0-rc.2.25502.107 ===    
-> Microsoft.Bcl.AsyncInterfaces v10.0.0-rc.2.25502.107
-> Microsoft.Extensions.DependencyInjection v10.0.0-rc.2.25502.107
-> Microsoft.Extensions.Logging.Abstractions v10.0.0-rc.2.25502.107
-> Microsoft.Extensions.Options v10.0.0-rc.2.25502.107
-> System.Diagnostics.DiagnosticSource v10.0.0-rc.2.25502.107
-> System.ValueTuple v4.6.1
Total dependencies: 6
=====================================
Для продолжения нажмите любую клавишу . . .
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
Для продолжения нажмите любую клавишу . . . 
```

### Запуск приложения

```bash
DepViz.exe
```
