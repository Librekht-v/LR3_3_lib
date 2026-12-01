package structures

import "errors"

// Stack реализует стек на базе односвязного списка
type Stack struct {
	list SinglyLinkedList
}

// NewStack создает пустой стек
func NewStack() *Stack {
	return &Stack{}
}

// Push помещает элемент на вершину стека
func (s *Stack) Push(value string) {
	s.list.PushHead(value)
}

// Pop снимает и возвращает верхний элемент стека
func (s *Stack) Pop() (string, error) {
	if s.list.Empty() {
		return "", errors.New("стек пуст")
	}
	return s.list.RemoveHead()
}

// Top возвращает верхний элемент без удаления
func (s *Stack) Top() (string, error) {
	if s.list.Empty() {
		return "", errors.New("стек пуст")
	}
	return s.list.HeadValue()
}

// Length возвращает число элементов в стеке
func (s *Stack) Length() int {
	return s.list.Length()
}

// Empty проверяет стек на пустоту
func (s *Stack) Empty() bool {
	return s.list.Empty()
}

// Clear очищает стек
func (s *Stack) Clear() {
	s.list.Clear()
}

// Values возвращает элементы стека от вершины к основанию
func (s *Stack) Values() []string {
	return s.list.Values()
}

// String возвращает строковое представление стека
func (s *Stack) String() string {
	return s.list.String()
}

// SaveText сохраняет стек в текстовый файл
func (s *Stack) SaveText(filename string) error {
	return s.list.SaveText(filename)
}

// LoadText загружает стек из текстового файла
func (s *Stack) LoadText(filename string) error {
	return s.list.LoadText(filename)
}

// SaveBinary сохраняет стек в бинарный файл
func (s *Stack) SaveBinary(filename string) error {
	return s.list.SaveBinary(filename)
}

// LoadBinary загружает стек из бинарного файла
func (s *Stack) LoadBinary(filename string) error {
	return s.list.LoadBinary(filename)
}
