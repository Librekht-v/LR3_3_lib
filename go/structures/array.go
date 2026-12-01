package structures

import "errors"

// Array представляет динамический массив строк
type Array struct {
	data []string
}

// NewArray создает пустой массив
func NewArray() *Array {
	return &Array{data: make([]string, 0)}
}

// PushBack добавляет элемент в конец массива
func (a *Array) PushBack(value string) {
	a.data = append(a.data, value)
}

// Insert вставляет элемент по индексу
func (a *Array) Insert(index int, value string) error {
	if index < 0 || index > len(a.data) {
		return errors.New("индекс массива вне диапазона")
	}
	a.data = append(a.data, "")
	copy(a.data[index+1:], a.data[index:])
	a.data[index] = value
	return nil
}

// Get возвращает элемент по индексу
func (a *Array) Get(index int) (string, error) {
	if index < 0 || index >= len(a.data) {
		return "", errors.New("индекс массива вне диапазона")
	}
	return a.data[index], nil
}

// RemoveAt удаляет элемент по индексу
func (a *Array) RemoveAt(index int) (string, error) {
	if index < 0 || index >= len(a.data) {
		return "", errors.New("индекс массива вне диапазона")
	}
	removed := a.data[index]
	a.data = append(a.data[:index], a.data[index+1:]...)
	return removed, nil
}

// Set заменяет значение элемента по индексу
func (a *Array) Set(index int, value string) error {
	if index < 0 || index >= len(a.data) {
		return errors.New("индекс массива вне диапазона")
	}
	a.data[index] = value
	return nil
}

// Length возвращает количество элементов
func (a *Array) Length() int {
	return len(a.data)
}

// Empty проверяет массив на пустоту
func (a *Array) Empty() bool {
	return len(a.data) == 0
}

// Clear очищает массив
func (a *Array) Clear() {
	a.data = a.data[:0]
}

// Values возвращает копию элементов
func (a *Array) Values() []string {
	out := make([]string, len(a.data))
	copy(out, a.data)
	return out
}

// String возвращает строковое представление массива
func (a *Array) String() string {
	return joinValues(a.data)
}

// SaveText сохраняет массив в текстовый файл
func (a *Array) SaveText(filename string) error {
	return saveStringsText(filename, a.data)
}

// LoadText загружает массив из текстового файла
func (a *Array) LoadText(filename string) error {
	items, err := loadStringsText(filename)
	if err != nil {
		return err
	}
	a.data = items
	return nil
}

// SaveBinary сохраняет массив в бинарный файл
func (a *Array) SaveBinary(filename string) error {
	return saveStringsBinary(filename, a.data)
}

// LoadBinary загружает массив из бинарного файла
func (a *Array) LoadBinary(filename string) error {
	items, err := loadStringsBinary(filename)
	if err != nil {
		return err
	}
	a.data = items
	return nil
}
