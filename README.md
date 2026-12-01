# Лабораторная работа №3 — Объектно-ориентированное программирование

Вариант 13 (нечётный). Студент: Либрехт Виталий Юрьевич, гр. АИ-52.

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

## Сборка и проверка

### C++

```bash
cd cpp
./build_reports.sh
./build_app/lab3
./build_app/lab3_bench
cppcheck --enable=warning,style,performance,portability --std=c++17 --suppress=missingIncludeSystem -Iinclude src tests bench
```

### Go

```bash
cd go
go build -o lab3-go .
./lab3-go
go test -v -coverprofile=coverage.out ./structures
go tool cover -html=coverage.out -o coverage.html
go test -bench=. -benchmem ./structures
go vet ./...
golangci-lint run ./...
```
