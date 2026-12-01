package structures

// treeNode описывает узел полного бинарного дерева
type treeNode struct {
	value string
	left  *treeNode
	right *treeNode
}

// CompleteBinaryTree реализует полное бинарное дерево из лр1
type CompleteBinaryTree struct {
	root *treeNode
	size int
}

// NewCompleteBinaryTree создает пустое полное бинарное дерево
func NewCompleteBinaryTree() *CompleteBinaryTree {
	return &CompleteBinaryTree{}
}

// Insert добавляет элемент по уровням с сохранением полноты
func (t *CompleteBinaryTree) Insert(value string) {
	newNode := &treeNode{value: value}
	if t.root == nil {
		t.root = newNode
		t.size++
		return
	}
	queue := []*treeNode{t.root}
	for len(queue) > 0 {
		cur := queue[0]
		queue = queue[1:]

		if cur.left == nil {
			cur.left = newNode
			t.size++
			return
		}
		queue = append(queue, cur.left)

		if cur.right == nil {
			cur.right = newNode
			t.size++
			return
		}
		queue = append(queue, cur.right)
	}
}

// Find ищет элемент в ширину и возвращает позицию или -1
func (t *CompleteBinaryTree) Find(value string) int {
	if t.root == nil {
		return -1
	}
	queue := []*treeNode{t.root}
	idx := 0
	for len(queue) > 0 {
		cur := queue[0]
		queue = queue[1:]

		if cur.value == value {
			return idx
		}
		if cur.left != nil {
			queue = append(queue, cur.left)
		}
		if cur.right != nil {
			queue = append(queue, cur.right)
		}
		idx++
	}
	return -1
}

// IsComplete проверяет выполнение свойства полноты дерева
func (t *CompleteBinaryTree) IsComplete() bool {
	if t.root == nil {
		return true
	}
	queue := []*treeNode{t.root}
	reachedEnd := false
	for len(queue) > 0 {
		cur := queue[0]
		queue = queue[1:]

		if cur.left != nil {
			if reachedEnd {
				return false
			}
			queue = append(queue, cur.left)
		} else {
			reachedEnd = true
		}

		if cur.right != nil {
			if reachedEnd {
				return false
			}
			queue = append(queue, cur.right)
		} else {
			reachedEnd = true
		}
	}
	return true
}

// Size возвращает число узлов дерева
func (t *CompleteBinaryTree) Size() int {
	return t.size
}

// Empty проверяет дерево на пустоту
func (t *CompleteBinaryTree) Empty() bool {
	return t.size == 0
}

// Clear очищает дерево
func (t *CompleteBinaryTree) Clear() {
	t.root = nil
	t.size = 0
}

// Values возвращает элементы в порядке обхода в ширину
func (t *CompleteBinaryTree) Values() []string {
	out := make([]string, 0, t.size)
	if t.root == nil {
		return out
	}
	queue := []*treeNode{t.root}
	for len(queue) > 0 {
		cur := queue[0]
		queue = queue[1:]
		out = append(out, cur.value)
		if cur.left != nil {
			queue = append(queue, cur.left)
		}
		if cur.right != nil {
			queue = append(queue, cur.right)
		}
	}
	return out
}

// String возвращает строковое представление дерева
func (t *CompleteBinaryTree) String() string {
	return joinValues(t.Values())
}

// SaveText сохраняет дерево в текстовый файл
func (t *CompleteBinaryTree) SaveText(filename string) error {
	return saveStringsText(filename, t.Values())
}

// LoadText загружает дерево из текстового файла
func (t *CompleteBinaryTree) LoadText(filename string) error {
	items, err := loadStringsText(filename)
	if err != nil {
		return err
	}
	t.Clear()
	for _, item := range items {
		t.Insert(item)
	}
	return nil
}

// SaveBinary сохраняет дерево в бинарный файл
func (t *CompleteBinaryTree) SaveBinary(filename string) error {
	return saveStringsBinary(filename, t.Values())
}

// LoadBinary загружает дерево из бинарного файла
func (t *CompleteBinaryTree) LoadBinary(filename string) error {
	items, err := loadStringsBinary(filename)
	if err != nil {
		return err
	}
	t.Clear()
	for _, item := range items {
		t.Insert(item)
	}
	return nil
}
