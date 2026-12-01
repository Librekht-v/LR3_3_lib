package structures

import "errors"

// Queue реализует очередь на базе двусвязного списка
type Queue struct {
	list DoublyLinkedList
}

// NewQueue создает пустую очередь
func NewQueue() *Queue {
	return &Queue{}
}

// Push добавляет элемент в конец очереди
func (q *Queue) Push(value string) {
	q.list.PushTail(value)
}

// Pop извлекает первый элемент из очереди
func (q *Queue) Pop() (string, error) {
	if q.list.Empty() {
		return "", errors.New("очередь пуста")
	}
	return q.list.RemoveHead()
}

// Front возвращает первый элемент без удаления
func (q *Queue) Front() (string, error) {
	if q.list.Empty() {
		return "", errors.New("очередь пуста")
	}
	return q.list.HeadValue()
}

// Length возвращает размер очереди
func (q *Queue) Length() int {
	return q.list.Length()
}

// Empty проверяет очередь на пустоту
func (q *Queue) Empty() bool {
	return q.list.Empty()
}

// Clear очищает очередь
func (q *Queue) Clear() {
	q.list.Clear()
}

// Values возвращает элементы очереди в порядке извлечения
func (q *Queue) Values() []string {
	return q.list.Values()
}

// String возвращает строковое представление очереди
func (q *Queue) String() string {
	return q.list.String()
}

// SaveText сохраняет очередь в текстовый файл
func (q *Queue) SaveText(filename string) error {
	return q.list.SaveText(filename)
}

// LoadText загружает очередь из текстового файла
func (q *Queue) LoadText(filename string) error {
	return q.list.LoadText(filename)
}

// SaveBinary сохраняет очередь в бинарный файл
func (q *Queue) SaveBinary(filename string) error {
	return q.list.SaveBinary(filename)
}

// LoadBinary загружает очередь из бинарного файла
func (q *Queue) LoadBinary(filename string) error {
	return q.list.LoadBinary(filename)
}
