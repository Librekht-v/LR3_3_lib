package structures

type treeNode struct {
	value string
	left  *treeNode
	right *treeNode
}

//полное дерево
type CompleteBinaryTree struct {
	root *treeNode
	size int
}

func NewCompleteBinaryTree() *CompleteBinaryTree {
	return &CompleteBinaryTree{}
}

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

func (t *CompleteBinaryTree) Size() int {
	return t.size
}

func (t *CompleteBinaryTree) Empty() bool {
	return t.size == 0
}

func (t *CompleteBinaryTree) Clear() {
	t.root = nil
	t.size = 0
}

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

func (t *CompleteBinaryTree) String() string {
	return joinValues(t.Values())
}

func (t *CompleteBinaryTree) SaveText(filename string) error {
	return saveStringsText(filename, t.Values())
}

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

func (t *CompleteBinaryTree) SaveBinary(filename string) error {
	return saveStringsBinary(filename, t.Values())
}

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
