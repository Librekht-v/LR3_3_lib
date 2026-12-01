package structures

import "errors"

// singlyNode описывает узел односвязного списка
type singlyNode struct {
	value string
	next  *singlyNode
}

// SinglyLinkedList реализует односвязный список строк
type SinglyLinkedList struct {
	head *singlyNode
	size int
}

// NewSinglyLinkedList создает пустой односвязный список
func NewSinglyLinkedList() *SinglyLinkedList {
	return &SinglyLinkedList{}
}

// PushHead добавляет элемент в начало списка
func (l *SinglyLinkedList) PushHead(value string) {
	l.head = &singlyNode{value: value, next: l.head}
	l.size++
}

// PushTail добавляет элемент в конец списка
func (l *SinglyLinkedList) PushTail(value string) {
	node := &singlyNode{value: value}
	if l.head == nil {
		l.head = node
		l.size++
		return
	}
	cur := l.head
	for cur.next != nil {
		cur = cur.next
	}
	cur.next = node
	l.size++
}

// InsertBefore вставляет элемент перед заданным значением
func (l *SinglyLinkedList) InsertBefore(target, value string) error {
	if l.head == nil {
		return errors.New("список пуст")
	}
	if l.head.value == target {
		l.PushHead(value)
		return nil
	}
	prev := l.head
	for prev.next != nil && prev.next.value != target {
		prev = prev.next
	}
	if prev.next == nil {
		return errors.New("целевое значение не найдено")
	}
	prev.next = &singlyNode{value: value, next: prev.next}
	l.size++
	return nil
}

// InsertAfter вставляет элемент после заданного значения
func (l *SinglyLinkedList) InsertAfter(target, value string) error {
	cur := l.head
	for cur != nil && cur.value != target {
		cur = cur.next
	}
	if cur == nil {
		return errors.New("целевое значение не найдено")
	}
	cur.next = &singlyNode{value: value, next: cur.next}
	l.size++
	return nil
}

// RemoveHead удаляет первый элемент списка
func (l *SinglyLinkedList) RemoveHead() (string, error) {
	if l.head == nil {
		return "", errors.New("список пуст")
	}
	removed := l.head.value
	l.head = l.head.next
	l.size--
	return removed, nil
}

// RemoveTail удаляет последний элемент списка
func (l *SinglyLinkedList) RemoveTail() (string, error) {
	if l.head == nil {
		return "", errors.New("список пуст")
	}
	if l.head.next == nil {
		return l.RemoveHead()
	}
	prev := l.head
	for prev.next.next != nil {
		prev = prev.next
	}
	removed := prev.next.value
	prev.next = nil
	l.size--
	return removed, nil
}

// RemoveBefore удаляет элемент перед заданным значением
func (l *SinglyLinkedList) RemoveBefore(target string) (string, error) {
	if l.head == nil || l.head.value == target {
		return "", errors.New("перед целевым значением нет элемента")
	}
	if l.head.next != nil && l.head.next.value == target {
		return l.RemoveHead()
	}
	beforePrev := l.head
	for beforePrev.next != nil && beforePrev.next.next != nil && beforePrev.next.next.value != target {
		beforePrev = beforePrev.next
	}
	if beforePrev.next == nil || beforePrev.next.next == nil {
		return "", errors.New("целевое значение не найдено")
	}
	removed := beforePrev.next.value
	beforePrev.next = beforePrev.next.next
	l.size--
	return removed, nil
}

// RemoveAfter удаляет элемент после заданного значения
func (l *SinglyLinkedList) RemoveAfter(target string) (string, error) {
	cur := l.head
	for cur != nil && cur.value != target {
		cur = cur.next
	}
	if cur == nil {
		return "", errors.New("целевое значение не найдено")
	}
	if cur.next == nil {
		return "", errors.New("после целевого значения нет элемента")
	}
	removed := cur.next.value
	cur.next = cur.next.next
	l.size--
	return removed, nil
}

// RemoveValue удаляет первое вхождение значения
func (l *SinglyLinkedList) RemoveValue(value string) bool {
	if l.head == nil {
		return false
	}
	if l.head.value == value {
		_, _ = l.RemoveHead()
		return true
	}
	prev := l.head
	for prev.next != nil && prev.next.value != value {
		prev = prev.next
	}
	if prev.next == nil {
		return false
	}
	prev.next = prev.next.next
	l.size--
	return true
}

// Find возвращает индекс элемента или -1
func (l *SinglyLinkedList) Find(value string) int {
	cur := l.head
	idx := 0
	for cur != nil {
		if cur.value == value {
			return idx
		}
		cur = cur.next
		idx++
	}
	return -1
}

// HeadValue возвращает значение головы списка
func (l *SinglyLinkedList) HeadValue() (string, error) {
	if l.head == nil {
		return "", errors.New("список пуст")
	}
	return l.head.value, nil
}

// Length возвращает длину списка
func (l *SinglyLinkedList) Length() int {
	return l.size
}

// Empty проверяет список на пустоту
func (l *SinglyLinkedList) Empty() bool {
	return l.head == nil
}

// Clear очищает список
func (l *SinglyLinkedList) Clear() {
	l.head = nil
	l.size = 0
}

// Values возвращает срез значений списка
func (l *SinglyLinkedList) Values() []string {
	out := make([]string, 0, l.size)
	cur := l.head
	for cur != nil {
		out = append(out, cur.value)
		cur = cur.next
	}
	return out
}

// String возвращает строковое представление списка
func (l *SinglyLinkedList) String() string {
	return joinValues(l.Values())
}

// SaveText сохраняет список в текстовый файл
func (l *SinglyLinkedList) SaveText(filename string) error {
	return saveStringsText(filename, l.Values())
}

// LoadText загружает список из текстового файла
func (l *SinglyLinkedList) LoadText(filename string) error {
	items, err := loadStringsText(filename)
	if err != nil {
		return err
	}
	l.Clear()
	for i := len(items) - 1; i >= 0; i-- {
		l.PushHead(items[i])
	}
	return nil
}

// SaveBinary сохраняет список в бинарный файл
func (l *SinglyLinkedList) SaveBinary(filename string) error {
	return saveStringsBinary(filename, l.Values())
}

// LoadBinary загружает список из бинарного файла
func (l *SinglyLinkedList) LoadBinary(filename string) error {
	items, err := loadStringsBinary(filename)
	if err != nil {
		return err
	}
	l.Clear()
	for i := len(items) - 1; i >= 0; i-- {
		l.PushHead(items[i])
	}
	return nil
}
