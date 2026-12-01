ЛР3 - ООП
Вариант 13 

## Структура проекта

- `cpp/` — многофайловая реализация на C++17:
  - `include/`, `src/` — классы структур данных (`ArrayStructure`, `SinglyLinkedList`, `DoublyLinkedList`, `StackStructure`, `QueueStructure`, `CompleteBinaryTree`, `LinearProbingHashTable`, `DoubleHashingHashTable`) с текстовой и бинарной сериализацией.
  - `tests/` — юнит-тесты в `GoogleTest`, `Boost.Test` и `Catch2`.
  - `bench/` — бенчмарки производительности в `Google Benchmark`.
  - `build_reports.sh` — сборка, запуск всех тестов и генерация HTML-отчётов о покрытии через `gcovr`.
- `go/` — многофайловая реализация на Go:
  - `structures/` — структуры данных, тесты (`testing` + `testify`), бенчмарки (`go test -bench`).
  - `main.go` — демонстрационная программа.
- `assets/` — скриншоты работы линтеров, тестов, отчётов о покрытии, бенчмарков и UML-диаграммы.
- `report/` — отчёт по лабораторной работе (`ЛР3_ЛИБРЕХТ_АИ52.docx`).
