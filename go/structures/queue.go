package structures

import "errors"

//очередь на списке
type Queue struct {
	list DoublyLinkedList
}

func NewQueue() *Queue {
	return &Queue{}
}

func (q *Queue) Push(value string) {
	q.list.PushTail(value)
}

func (q *Queue) Pop() (string, error) {
	if q.list.Empty() {
		return "", errors.New("очередь пуста")
	}
	return q.list.RemoveHead()
}

func (q *Queue) Front() (string, error) {
	if q.list.Empty() {
		return "", errors.New("очередь пуста")
	}
	return q.list.HeadValue()
}

func (q *Queue) Length() int {
	return q.list.Length()
}

func (q *Queue) Empty() bool {
	return q.list.Empty()
}

func (q *Queue) Clear() {
	q.list.Clear()
}

func (q *Queue) Values() []string {
	return q.list.Values()
}

func (q *Queue) String() string {
	return q.list.String()
}

func (q *Queue) SaveText(filename string) error {
	return q.list.SaveText(filename)
}

func (q *Queue) LoadText(filename string) error {
	return q.list.LoadText(filename)
}

func (q *Queue) SaveBinary(filename string) error {
	return q.list.SaveBinary(filename)
}

func (q *Queue) LoadBinary(filename string) error {
	return q.list.LoadBinary(filename)
}
