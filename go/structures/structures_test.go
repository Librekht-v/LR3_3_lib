package structures

import (
	"encoding/binary"
	"os"
	"path/filepath"
	"testing"

	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

func TestArrayOperationsAndSerialization(t *testing.T) {
	arr := NewArray()
	assert.True(t, arr.Empty())

	arr.PushBack("a")
	arr.PushBack("c")
	require.NoError(t, arr.Insert(1, "b"))
	require.NoError(t, arr.Insert(0, "start"))
	assert.Equal(t, 4, arr.Length())

	val, err := arr.Get(2)
	require.NoError(t, err)
	assert.Equal(t, "b", val)

	require.NoError(t, arr.Set(2, "B"))
	removed, err := arr.RemoveAt(0)
	require.NoError(t, err)
	assert.Equal(t, "start", removed)
	assert.Equal(t, "[a, B, c]", arr.String())

	assert.Error(t, arr.Insert(10, "x"))
	_, err = arr.Get(10)
	assert.Error(t, err)
	assert.Error(t, arr.Set(10, "x"))
	_, err = arr.RemoveAt(10)
	assert.Error(t, err)

	dir := t.TempDir()
	txtPath := filepath.Join(dir, "arr.txt")
	binPath := filepath.Join(dir, "arr.bin")
	arr.PushBack("line1\\ok\nline2\rret")

	require.NoError(t, arr.SaveText(txtPath))
	arrText := NewArray()
	require.NoError(t, arrText.LoadText(txtPath))
	assert.Equal(t, arr.String(), arrText.String())
	assert.Equal(t, arr.Length(), arrText.Length())

	require.NoError(t, arr.SaveBinary(binPath))
	arrBin := NewArray()
	require.NoError(t, arrBin.LoadBinary(binPath))
	assert.Equal(t, arr.String(), arrBin.String())
	assert.Equal(t, arr.Length(), arrBin.Length())

	assert.Error(t, arrText.LoadText(filepath.Join(dir, "missing.txt")))
	assert.Error(t, arrBin.LoadBinary(filepath.Join(dir, "missing.bin")))

	arr.Clear()
	assert.True(t, arr.Empty())

	//переход через границы блоков
	for i := 0; i < 130; i++ {
		arr.PushBack("v")
	}
	require.NoError(t, arr.Insert(0, "head"))
	v0, err := arr.Get(0)
	require.NoError(t, err)
	assert.Equal(t, "head", v0)
	_, err = arr.RemoveAt(0)
	require.NoError(t, err)
	for arr.Length() > 0 {
		_, err = arr.RemoveAt(arr.Length() - 1)
		require.NoError(t, err)
	}
	assert.True(t, arr.Empty())
}

func TestSinglyLinkedListOperationsAndSerialization(t *testing.T) {
	list := NewSinglyLinkedList()
	assert.True(t, list.Empty())
	_, err := list.RemoveHead()
	assert.Error(t, err)
	_, err = list.RemoveTail()
	assert.Error(t, err)
	_, err = list.HeadValue()
	assert.Error(t, err)
	assert.Error(t, list.InsertBefore("a", "x"))

	list.PushTail("b")
	list.PushHead("a")
	list.PushTail("d")
	require.NoError(t, list.InsertBefore("d", "c"))
	require.NoError(t, list.InsertBefore("a", "zero"))
	require.NoError(t, list.InsertAfter("d", "e"))

	headVal, err := list.HeadValue()
	require.NoError(t, err)
	assert.Equal(t, "zero", headVal)
	assert.Equal(t, 3, list.Find("c"))
	assert.Equal(t, -1, list.Find("none"))
	assert.Equal(t, 6, list.Length())

	removed, err := list.RemoveBefore("a")
	require.NoError(t, err)
	assert.Equal(t, "zero", removed)

	removed, err = list.RemoveBefore("c")
	require.NoError(t, err)
	assert.Equal(t, "b", removed)

	removed, err = list.RemoveAfter("d")
	require.NoError(t, err)
	assert.Equal(t, "e", removed)

	removed, err = list.RemoveTail()
	require.NoError(t, err)
	assert.Equal(t, "d", removed)

	assert.True(t, list.RemoveValue("c"))
	assert.False(t, list.RemoveValue("missing"))
	assert.True(t, list.RemoveValue("a"))
	assert.True(t, list.Empty())

	list.PushTail("single")
	removed, err = list.RemoveTail()
	require.NoError(t, err)
	assert.Equal(t, "single", removed)

	list.PushTail("m")
	assert.Error(t, list.InsertBefore("x", "y"))
	assert.Error(t, list.InsertAfter("x", "y"))
	_, err = list.RemoveBefore("m")
	assert.Error(t, err)
	_, err = list.RemoveBefore("x")
	assert.Error(t, err)
	_, err = list.RemoveAfter("m")
	assert.Error(t, err)
	_, err = list.RemoveAfter("x")
	assert.Error(t, err)

	list.PushTail("n")
	dir := t.TempDir()
	txtPath := filepath.Join(dir, "sl.txt")
	binPath := filepath.Join(dir, "sl.bin")
	require.NoError(t, list.SaveText(txtPath))
	require.NoError(t, list.SaveBinary(binPath))

	fromText := NewSinglyLinkedList()
	require.NoError(t, fromText.LoadText(txtPath))
	assert.Equal(t, "[m, n]", fromText.String())

	fromBin := NewSinglyLinkedList()
	require.NoError(t, fromBin.LoadBinary(binPath))
	assert.Equal(t, "[m, n]", fromBin.String())

	assert.Error(t, fromText.LoadText(filepath.Join(dir, "missing.txt")))
	assert.Error(t, fromBin.LoadBinary(filepath.Join(dir, "missing.bin")))
}

func TestDoublyLinkedListOperationsAndSerialization(t *testing.T) {
	list := NewDoublyLinkedList()
	_, err := list.RemoveHead()
	assert.Error(t, err)
	_, err = list.RemoveTail()
	assert.Error(t, err)
	_, err = list.HeadValue()
	assert.Error(t, err)

	list.PushHead("b")
	list.PushHead("a")
	list.PushTail("d")
	require.NoError(t, list.InsertBefore("a", "head"))
	require.NoError(t, list.InsertBefore("d", "c"))
	require.NoError(t, list.InsertAfter("d", "tail"))
	require.NoError(t, list.InsertAfter("a", "ab"))

	headVal, err := list.HeadValue()
	require.NoError(t, err)
	assert.Equal(t, "head", headVal)
	assert.Equal(t, 4, list.Find("c"))
	assert.Equal(t, -1, list.Find("none"))

	removed, err := list.RemoveBefore("a")
	require.NoError(t, err)
	assert.Equal(t, "head", removed)

	removed, err = list.RemoveAfter("d")
	require.NoError(t, err)
	assert.Equal(t, "tail", removed)

	assert.True(t, list.RemoveValue("ab"))
	assert.False(t, list.RemoveValue("none"))

	removed, err = list.RemoveTail()
	require.NoError(t, err)
	assert.Equal(t, "d", removed)

	removed, err = list.RemoveHead()
	require.NoError(t, err)
	assert.Equal(t, "a", removed)
	assert.Equal(t, []string{"c", "b"}, list.ValuesReverse())
	assert.Equal(t, 2, list.Length())

	assert.Error(t, list.InsertBefore("none", "x"))
	assert.Error(t, list.InsertAfter("none", "x"))
	_, err = list.RemoveBefore("b")
	assert.Error(t, err)
	_, err = list.RemoveBefore("none")
	assert.Error(t, err)
	_, err = list.RemoveAfter("c")
	assert.Error(t, err)
	_, err = list.RemoveAfter("none")
	assert.Error(t, err)

	dir := t.TempDir()
	txtPath := filepath.Join(dir, "dl.txt")
	binPath := filepath.Join(dir, "dl.bin")
	require.NoError(t, list.SaveText(txtPath))
	require.NoError(t, list.SaveBinary(binPath))

	fromText := NewDoublyLinkedList()
	require.NoError(t, fromText.LoadText(txtPath))
	assert.Equal(t, "[b, c]", fromText.String())

	fromBin := NewDoublyLinkedList()
	require.NoError(t, fromBin.LoadBinary(binPath))
	assert.Equal(t, "[b, c]", fromBin.String())
}

func TestStackQueueAndCompleteTree(t *testing.T) {
	st := NewStack()
	assert.True(t, st.Empty())
	_, err := st.Pop()
	assert.Error(t, err)
	_, err = st.Top()
	assert.Error(t, err)

	st.Push("10")
	st.Push("20")
	topVal, err := st.Top()
	require.NoError(t, err)
	assert.Equal(t, "20", topVal)
	assert.Equal(t, 2, st.Length())
	assert.Equal(t, "[20, 10]", st.String())

	dir := t.TempDir()
	require.NoError(t, st.SaveText(filepath.Join(dir, "st.txt")))
	require.NoError(t, st.SaveBinary(filepath.Join(dir, "st.bin")))

	popped, err := st.Pop()
	require.NoError(t, err)
	assert.Equal(t, "20", popped)
	st.Clear()
	assert.True(t, st.Empty())

	stText := NewStack()
	require.NoError(t, stText.LoadText(filepath.Join(dir, "st.txt")))
	assert.Equal(t, []string{"20", "10"}, stText.Values())

	stBin := NewStack()
	require.NoError(t, stBin.LoadBinary(filepath.Join(dir, "st.bin")))
	assert.Equal(t, []string{"20", "10"}, stBin.Values())

	q := NewQueue()
	assert.True(t, q.Empty())
	_, err = q.Pop()
	assert.Error(t, err)
	_, err = q.Front()
	assert.Error(t, err)

	q.Push("one")
	q.Push("two")
	frontVal, err := q.Front()
	require.NoError(t, err)
	assert.Equal(t, "one", frontVal)
	assert.Equal(t, 2, q.Length())
	assert.Equal(t, "[one, two]", q.String())

	require.NoError(t, q.SaveText(filepath.Join(dir, "q.txt")))
	require.NoError(t, q.SaveBinary(filepath.Join(dir, "q.bin")))

	qPop, err := q.Pop()
	require.NoError(t, err)
	assert.Equal(t, "one", qPop)
	q.Clear()
	assert.True(t, q.Empty())

	qText := NewQueue()
	require.NoError(t, qText.LoadText(filepath.Join(dir, "q.txt")))
	assert.Equal(t, []string{"one", "two"}, qText.Values())

	qBin := NewQueue()
	require.NoError(t, qBin.LoadBinary(filepath.Join(dir, "q.bin")))
	assert.Equal(t, []string{"one", "two"}, qBin.Values())

	tree := NewCompleteBinaryTree()
	assert.True(t, tree.Empty())
	assert.True(t, tree.IsComplete())
	assert.Equal(t, -1, tree.Find("x"))

	for i := 1; i <= 7; i++ {
		tree.Insert(string(rune('0' + i)))
	}
	assert.Equal(t, 7, tree.Size())
	assert.True(t, tree.IsComplete())
	assert.Equal(t, 3, tree.Find("4"))
	assert.Equal(t, -1, tree.Find("9"))
	assert.Equal(t, "[1, 2, 3, 4, 5, 6, 7]", tree.String())

	require.NoError(t, tree.SaveText(filepath.Join(dir, "tree.txt")))
	require.NoError(t, tree.SaveBinary(filepath.Join(dir, "tree.bin")))

	tText := NewCompleteBinaryTree()
	require.NoError(t, tText.LoadText(filepath.Join(dir, "tree.txt")))
	assert.Equal(t, tree.Values(), tText.Values())

	tBin := NewCompleteBinaryTree()
	require.NoError(t, tBin.LoadBinary(filepath.Join(dir, "tree.bin")))
	assert.Equal(t, tree.Values(), tBin.Values())

	assert.Error(t, tText.LoadText(filepath.Join(dir, "missing.txt")))
	assert.Error(t, tBin.LoadBinary(filepath.Join(dir, "missing.bin")))

	tree.Clear()
	assert.True(t, tree.Empty())
}

func TestHashTablesAndSerializationErrors(t *testing.T) {
	lh := NewLinearProbingHashTable(5)
	assert.True(t, lh.Empty())
	assert.Equal(t, 5, lh.Capacity())
	assert.True(t, lh.Insert(1, "a"))
	assert.True(t, lh.Insert(6, "b"))
	assert.True(t, lh.Insert(-4, "neg"))
	assert.False(t, lh.Insert(6, "B"))

	val, ok := lh.Find(6)
	assert.True(t, ok)
	assert.Equal(t, "B", val)
	_, ok = lh.Find(99)
	assert.False(t, ok)

	assert.True(t, lh.Remove(1))
	assert.False(t, lh.Remove(1))
	assert.False(t, lh.Remove(99))
	assert.True(t, lh.Insert(11, "reused"))
	assert.Greater(t, lh.Probes(), 0)
	lh.ResetProbes()
	assert.Equal(t, 0, lh.Probes())
	assert.NotEmpty(t, lh.String())

	dir := t.TempDir()
	require.NoError(t, lh.SaveText(filepath.Join(dir, "lh.txt")))
	require.NoError(t, lh.SaveBinary(filepath.Join(dir, "lh.bin")))

	lhText := NewLinearProbingHashTable(3)
	require.NoError(t, lhText.LoadText(filepath.Join(dir, "lh.txt")))
	val, ok = lhText.Find(11)
	assert.True(t, ok)
	assert.Equal(t, "reused", val)

	lhBin := NewLinearProbingHashTable(3)
	require.NoError(t, lhBin.LoadBinary(filepath.Join(dir, "lh.bin")))
	val, ok = lhBin.Find(6)
	assert.True(t, ok)
	assert.Equal(t, "B", val)

	lh.Clear()
	assert.True(t, lh.Empty())

	full := NewLinearProbingHashTable(1)
	assert.Equal(t, 2, full.Capacity())
	assert.True(t, full.Insert(1, "1"))
	assert.True(t, full.Insert(2, "2"))
	assert.False(t, full.Insert(3, "3"))
	_, ok = full.Find(3)
	assert.False(t, ok)
	assert.False(t, full.Remove(3))
	assert.True(t, full.Remove(1))
	assert.True(t, full.Insert(3, "3"))

	dh := NewDoubleHashingHashTable(6)
	assert.True(t, dh.Empty())
	assert.Equal(t, 7, dh.Capacity())
	assert.True(t, dh.Insert(1, "a"))
	assert.True(t, dh.Insert(8, "b"))
	assert.True(t, dh.Insert(15, "c"))
	assert.False(t, dh.Insert(8, "B"))

	val, ok = dh.Find(15)
	assert.True(t, ok)
	assert.Equal(t, "c", val)
	_, ok = dh.Find(99)
	assert.False(t, ok)

	assert.True(t, dh.Remove(8))
	assert.False(t, dh.Remove(8))
	assert.True(t, dh.Insert(22, "d"))
	assert.Equal(t, 3, dh.Size())
	assert.Greater(t, dh.Probes(), 0)
	dh.ResetProbes()
	assert.Equal(t, 0, dh.Probes())
	assert.NotEmpty(t, dh.String())

	require.NoError(t, dh.SaveText(filepath.Join(dir, "dh.txt")))
	require.NoError(t, dh.SaveBinary(filepath.Join(dir, "dh.bin")))

	dhText := NewDoubleHashingHashTable(3)
	require.NoError(t, dhText.LoadText(filepath.Join(dir, "dh.txt")))
	val, ok = dhText.Find(22)
	assert.True(t, ok)
	assert.Equal(t, "d", val)

	dhBin := NewDoubleHashingHashTable(3)
	require.NoError(t, dhBin.LoadBinary(filepath.Join(dir, "dh.bin")))
	val, ok = dhBin.Find(15)
	assert.True(t, ok)
	assert.Equal(t, "c", val)

	dh.Clear()
	assert.True(t, dh.Empty())

	//проверка битых файлов
	badText := filepath.Join(dir, "bad.txt")
	require.NoError(t, os.WriteFile(badText, []byte("invalid\n"), 0o600))
	assert.Error(t, NewArray().LoadText(badText))
	assert.Error(t, dhText.LoadText(badText))

	badPair := filepath.Join(dir, "bad_pair.txt")
	require.NoError(t, os.WriteFile(badPair, []byte("5 1\nnot_a_pair\n"), 0o600))
	assert.Error(t, dhText.LoadText(badPair))

	badBin := filepath.Join(dir, "bad.bin")
	f, err := os.Create(badBin)
	require.NoError(t, err)
	require.NoError(t, binary.Write(f, binary.LittleEndian, uint64(999999999)))
	require.NoError(t, f.Close())
	assert.Error(t, NewArray().LoadBinary(badBin))

	badPairBin := filepath.Join(dir, "bad_pair.bin")
	f2, err := os.Create(badPairBin)
	require.NoError(t, err)
	require.NoError(t, binary.Write(f2, binary.LittleEndian, uint64(1)))
	require.NoError(t, binary.Write(f2, binary.LittleEndian, uint64(0)))
	require.NoError(t, f2.Close())
	assert.Error(t, dhBin.LoadBinary(badPairBin))
}
