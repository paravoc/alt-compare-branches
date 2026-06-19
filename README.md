# ALT Linux Branch Compare

Утилита на C++ для сравнения бинарных пакетов между ветками репозитория ALT Linux. Проект состоит из CLI-приложения и общей библиотеки: он загружает данные через API ALT Linux, группирует пакеты по архитектурам и формирует JSON-отчет с различиями между двумя ветками.

## Что делает проект

- загружает список бинарных пакетов для выбранных веток ALT Linux
- сравнивает состав пакетов по архитектурам
- показывает пакеты, которые есть только в первой ветке
- показывает пакеты, которые есть только во второй ветке
- определяет, в какой ветке версия пакета новее
- сохраняет результат в структурированный JSON-файл

## Как это работает

Сравнение строится в несколько шагов:

1. Для каждой ветки выполняется запрос к API ALT Linux:
   `https://rdb.altlinux.org/api/export/branch_binary_packages/<branch>`
2. Ответ разбирается в набор объектов `Packet`
3. Пакеты группируются по архитектуре
4. Для каждой архитектуры сравниваются:
   - состав пакетов
   - версии и релизы пакетов с одинаковым именем
5. На выходе формируется единый JSON-отчет

## Структура проекта

```text
alt-compare-branches/
├── CMakeLists.txt
├── Containerfile
├── Makefile
├── include/
│   ├── api.hpp
│   ├── comparator.hpp
│   ├── compare_branches.hpp
│   └── packet.hpp
├── src/
│   ├── cli/
│   │   └── main.cpp
│   └── lib/
│       ├── api.cpp
│       ├── comparator.cpp
│       └── packet.cpp
└── README.md
```

## Основные модули

- `API` - загрузка данных из ALT Linux API и парсинг JSON
- `Packet` - модель пакета и логика сравнения версий и релизов
- `Comparator` - группировка по архитектурам и формирование итогового JSON
- `src/cli/main.cpp` - консольный интерфейс и сохранение результата в файл

## Зависимости

Для сборки нужны:

- `g++`
- `cmake`
- `make`
- `libcurl`
- `jsoncpp`
- `pkg-config`

Пример установки для ALT Linux / Linux-систем:

```bash
sudo apt-get install g++ cmake make libcurl-devel jsoncpp-devel pkg-config
```

## Сборка

Через CMake:

```bash
git clone https://github.com/paravoc/alt-compare-branches.git
cd alt-compare-branches
cmake -S . -B build
cmake --build build
```

После сборки бинарник будет доступен по пути:

```bash
./build/package-comparator
```

## Использование CLI

```bash
./build/package-comparator <branch1> <branch2> <output_file>
```

Примеры:

```bash
./build/package-comparator p10 p9 comparison.json
./build/package-comparator sisyphus p11 result.json
./build/package-comparator p9 p10 output.json
```

## Формат результата

Результат сохраняется в JSON, сгруппированный по архитектурам.

Пример:

```json
{
  "x86_64": {
    "only_in_first": [
      "package-name-1",
      "package-name-2"
    ],
    "only_in_second": [
      "package-name-3"
    ],
    "newer_in_first": [
      {
        "name": "package-name-4",
        "first_version": "2.4.1-alt2",
        "second_version": "2.3.9-alt1"
      }
    ],
    "newer_in_second": [
      {
        "name": "package-name-5",
        "first_version": "1.0.0-alt1",
        "second_version": "1.2.0-alt3"
      }
    ]
  }
}
```

Где:

- `only_in_first` - пакеты есть только в первой ветке
- `only_in_second` - пакеты есть только во второй ветке
- `newer_in_first` - пакет присутствует в обеих ветках, но версия новее в первой
- `newer_in_second` - пакет присутствует в обеих ветках, но версия новее во второй

## Контейнерный запуск

Сборка образа:

```bash
podman build -t branch-comparator .
```

Запуск:

```bash
podman run --rm branch-comparator
```

Запуск с явным сравнением веток:

```bash
podman run --rm branch-comparator ./build/package-comparator sisyphus p11 /app/custom_result.json
```

## Библиотека

Проект также собирает общую библиотеку:

```text
libpackagecompare.so
```

Ее можно использовать в других C++ проектах, если нужно вынести сравнение веток в отдельный сервис, CLI или внутренний инструмент.

## Технические детали

- стандарт языка: `C++17`
- сетевые запросы: `libcurl`
- разбор JSON: `jsoncpp`
- формат вывода: pretty-printed JSON
- сборка: `CMake`

## Ограничения текущей реализации

- сравнение версий реализовано через разбор числовых частей версии
- релизы сравниваются по числу после префикса `alt`
- логика рассчитана на структуру ответа текущего ALT Linux API

Для учебного и инженерного проекта это дает понятную и рабочую базу, которую дальше можно расширять более точным RPM-version comparison, тестами и дополнительными форматами вывода.
