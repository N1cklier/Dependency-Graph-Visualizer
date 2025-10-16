# Dependency Graph Visualizer

**Автор:** Марюнин Никита Викторович  

## Общее описание

Разработан инструмент визуализации графа зависимостей для менеджера пакетов. Особенность проекта - самостоятельная реализация анализа зависимостей без использования готовых менеджеров пакетов или библиотек.

### Этап 1: Минимальный прототип с конфигурацией

Создано минимальное CLI-приложение с настраиваемыми параметрами через конфигурационный файл.

## Функции и настройки

### Реализованные функции

- **Загрузка конфигурации** из INI-файла
- **Валидация параметров** с обработкой ошибок
- **Преобразование типов** данных (string, int, bool)
- **Вывод всех параметров** в формате ключ-значение

### Настраиваемые параметры (config.ini)

**Обязательные параметры:**
- `package_name` (string) - Имя анализируемого пакета
- `repository_url` (string) - URL репозитория или путь к файлу
- `test_mode` (boolean) - Режим работы с тестовым репозиторием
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

## Сборка проекта и запуск

### Через run.bat

run.bat

### Ручная сборка

```bash
# Компиляция GCC
g++ -g -o DepViz.exe *.cpp
# Или компиляция MSVC
cl.exe /EHsc /Fe:DepViz.exe *.cpp
```

### Поддерживаемые компиляторы

- GCC (через MSYS2)
- MSVC (Visual Studio 2022)

## Примеры использования

### Конфигурационный файл (config.ini)

```ini
package_name = depviz
repository_url = https://gitflic.ru/project/marin_add/depviz
test_mode = true
version = 1.0.0
max_depth = 5
filter = dep
```

### Запуск приложения

```bash
DepViz.exe
```

## Пример вывода программы

```text
=== Configuration Parameters ===
filter = dep
max_depth = 5
package_name = depviz
repository_url = https://gitflic.ru/project/marin_add/depviz
test_mode = true
version = 1.0.0
================================

=== Parameter Validation ===
+ Package name: depviz
+ Repository URL: https://gitflic.ru/project/marin_add/depviz
+ Test mode: enabled
+ Package version: 1.0.0
+ Max depth: 5
+ Filter: dep
+ All parameters are valid
```

## Пример обработки ошибки

```text
Error: Parameter 'max_depth' not found in configuration file
```