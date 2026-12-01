package structures

import "errors"

// doublyNode описывает узел двусвязного списка
type doublyNode struct {
	value string
	prev  *doublyNode
	next  *doublyNode
}

// DoublyLinkedList реализует двусвязный список строк
type DoublyLinkedList struct {
	head *doublyNode
	tail *doublyNode
	size int
}

// NewDoublyLinkedList создает пустой двусвязный список
func NewDoublyLinkedList() *DoublyLinkedList {
	return &DoublyLinkedList{}
}

// PushHead добавляет элемент в начало списка
func (l *DoublyLinkedList) PushHead(value string) {
	node := &doublyNode{value: value, next: l.head}
	if l.head != nil {
		l.head.prev = node
	} else {
		l.tail = node
	}
	l.head = node
	l.size++
}

// PushTail добавляет элемент в конец списка
func (l *DoublyLinkedList) PushTail(value string) {
	node := &doublyNode{value: value, prev: l.tail}
	if l.tail != nil {
		l.tail.next = node
	} else {
		l.head = node
	}
	l.tail = node
	l.size++
}

func (l *DoublyLinkedList) findNode(value string) *doublyNode {
	cur := l.head
	for cur != nil {
		if cur.value == value {
			return cur
		}
		cur = cur.next
	}
	return nil
}

func (l *DoublyLinkedList) unlink(node *doublyNode) string {
	removed := node.value
	if node.prev != nil {
		node.prev.next = node.next
	} else {
		l.head = node.next
	}
	if node.next != nil {
		node.next.prev = node.prev
	} else {
		l.tail = node.prev
	}
	l.size--
	return removed
}

// InsertBefore вставляет элемент перед заданным значением
func (l *DoublyLinkedList) InsertBefore(target, value string) error {
	targetNode := l.findNode(target)
	if targetNode == nil {
		return errors.New("целевое значение не найдено")
	}
	if targetNode == l.head {
		l.PushHead(value)
		return nil
	}
	node := &doublyNode{value: value, prev: targetNode.prev, next: targetNode}
	targetNode.prev.next = node
	targetNode.prev = node
	l.size++
	return nil
}

// InsertAfter вставляет элемент после заданного значения
func (l *DoublyLinkedList) InsertAfter(target, value string) error {
	targetNode := l.findNode(target)
	if targetNode == nil {
		return errors.New("целевое значение не найдено")
	}
	if targetNode == l.tail {
		l.PushTail(value)
		return nil
	}
	node := &doublyNode{value: value, prev: targetNode, next: targetNode.next}
	targetNode.next.prev = node
	targetNode.next = node
	l.size++
	return nil
}

// RemoveHead удаляет первый элемент списка
func (l *DoublyLinkedList) RemoveHead() (string, error) {
	if l.head == nil {
		return "", errors.New("список пуст")
	}
	return l.unlink(l.head), nil
}

// RemoveTail удаляет последний элемент списка
func (l *DoublyLinkedList) RemoveTail() (string, error) {
	if l.tail == nil {
		return "", errors.New("список пуст")
	}
	return l.unlink(l.tail), nil
}

// RemoveBefore удаляет элемент перед заданным значением
func (l *DoublyLinkedList) RemoveBefore(target string) (string, error) {
	targetNode := l.findNode(target)
	if targetNode == nil {
		return "", errors.New("целевое значение не найдено")
	}
	if targetNode.prev == nil {
		return "", errors.New("перед целевым значением нет элемента")
	}
	return l.unlink(targetNode.prev), nil
}

// RemoveAfter удаляет элемент после заданного значения
func (l *DoublyLinkedList) RemoveAfter(target string) (string, error) {
	targetNode := l.findNode(target)
	if targetNode == nil {
		return "", errors.New("целевое значение не найдено")
	}
	if targetNode.next == nil {
		return "", errors.New("после целевого значения нет элемента")
	}
	return l.unlink(targetNode.next), nil
}

// RemoveValue удаляет элемент по значению
func (l *DoublyLinkedList) RemoveValue(value string) bool {
	node := l.findNode(value)
	if node == nil {
		return false
	}
	l.unlink(node)
	return true
}

// Find ищет элемент и возвращает индекс или -1
func (l *DoublyLinkedList) Find(value string) int {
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

// HeadValue возвращает значение первого элемента
func (l *DoublyLinkedList) HeadValue() (string, error) {
	if l.head == nil {
		return "", errors.New("список пуст")
	}
	return l.head.value, nil
}

// Length возвращает длину списка
func (l *DoublyLinkedList) Length() int {
	return l.size
}

// Empty проверяет список на пустоту
func (l *DoublyLinkedList) Empty() bool {
	return l.head == nil
}

// Clear очищает список
func (l *DoublyLinkedList) Clear() {
	l.head = nil
	l.tail = nil
	l.size = 0
}

// Values возвращает элементы в прямом порядке
func (l *DoublyLinkedList) Values() []string {
	out := make([]string, 0, l.size)
	cur := l.head
	for cur != nil {
		out = append(out, cur.value)
		cur = cur.next
	}
	return out
}

// ValuesReverse возвращает элементы в обратном порядке
func (l *DoublyLinkedList) ValuesReverse() []string {
	out := make([]string, 0, l.size)
	cur := l.tail
	for cur != nil {
		out = append(out, cur.value)
		cur = cur.prev
	}
	return out
}

// String возвращает строковое представление списка
func (l *DoublyLinkedList) String() string {
	return joinValues(l.Values())
}

// SaveText сохраняет список в текстовый файл
func (l *DoublyLinkedList) SaveText(filename string) error {
	return saveStringsText(filename, l.Values())
}

// LoadText загружает список из текстового файла
func (l *DoublyLinkedList) LoadText(filename string) error {
	items, err := loadStringsText(filename)
	if err != nil {
		return err
	}
	l.Clear()
	for _, item := range items {
		l.PushTail(item)
	}
	return nil
}

// SaveBinary сохраняет список в бинарный файл
func (l *DoublyLinkedList) SaveBinary(filename string) error {
	return saveStringsBinary(filename, l.Values())
}

// LoadBinary загружает список из бинарного файла
func (l *DoublyLinkedList) LoadBinary(filename string) error {
	items, err := loadStringsBinary(filename)
	if err != nil {
		return err
	}
	l.Clear()
	for _, item := range items {
		l.PushTail(item)
	}
	return nil
}
