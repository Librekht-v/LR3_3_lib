package structures

import "errors"

//стек на списке
type Stack struct {
	list SinglyLinkedList
}

func NewStack() *Stack {
	return &Stack{}
}

func (s *Stack) Push(value string) {
	s.list.PushHead(value)
}

func (s *Stack) Pop() (string, error) {
	if s.list.Empty() {
		return "", errors.New("стек пуст")
	}
	return s.list.RemoveHead()
}

func (s *Stack) Top() (string, error) {
	if s.list.Empty() {
		return "", errors.New("стек пуст")
	}
	return s.list.HeadValue()
}

func (s *Stack) Length() int {
	return s.list.Length()
}

func (s *Stack) Empty() bool {
	return s.list.Empty()
}

func (s *Stack) Clear() {
	s.list.Clear()
}

func (s *Stack) Values() []string {
	return s.list.Values()
}

func (s *Stack) String() string {
	return s.list.String()
}

func (s *Stack) SaveText(filename string) error {
	return s.list.SaveText(filename)
}

func (s *Stack) LoadText(filename string) error {
	return s.list.LoadText(filename)
}

func (s *Stack) SaveBinary(filename string) error {
	return s.list.SaveBinary(filename)
}

func (s *Stack) LoadBinary(filename string) error {
	return s.list.LoadBinary(filename)
}
