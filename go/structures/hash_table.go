package structures

import (
	"fmt"
	"strings"
)

type slotState int

const (
	slotEmpty slotState = iota
	slotOccupied
	slotDeleted
)

type hashEntry struct {
	state slotState
	key   int
	value string
}

func positiveModulo(value int, size int) int {
	result := value % size
	if result < 0 {
		return result + size
	}
	return result
}

func nextPrime(minCap int) int {
	isPrime := func(n int) bool {
		if n < 2 {
			return false
		}
		for d := 2; d*d <= n; d++ {
			if n%d == 0 {
				return false
			}
		}
		return true
	}
	candidate := minCap
	for !isPrime(candidate) {
		candidate++
	}
	return candidate
}

func formatHashCells(cells []hashEntry) string {
	var out strings.Builder
	out.WriteByte('{')
	first := true
	for _, cell := range cells {
		if cell.state == slotOccupied {
			if !first {
				out.WriteString(", ")
			}
			fmt.Fprintf(&out, "%d: %s", cell.key, cell.value)
			first = false
		}
	}
	out.WriteByte('}')
	return out.String()
}

func collectPairs(cells []hashEntry, count int) []hashPair {
	items := make([]hashPair, 0, count)
	for _, cell := range cells {
		if cell.state == slotOccupied {
			items = append(items, hashPair{key: cell.key, value: cell.value})
		}
	}
	return items
}

//линейное пробирование
type LinearProbingHashTable struct {
	cells  []hashEntry
	size   int
	probes int
}

func NewLinearProbingHashTable(capacity int) *LinearProbingHashTable {
	if capacity < 2 {
		capacity = 2
	}
	return &LinearProbingHashTable{cells: make([]hashEntry, capacity)}
}

func (t *LinearProbingHashTable) Insert(key int, value string) bool {
	capLen := len(t.cells)
	start := positiveModulo(key, capLen)
	firstDeleted := -1

	for attempt := 0; attempt < capLen; attempt++ {
		index := (start + attempt) % capLen
		t.probes++
		cell := &t.cells[index]
		if cell.state == slotEmpty {
			target := index
			if firstDeleted != -1 {
				target = firstDeleted
			}
			t.cells[target] = hashEntry{state: slotOccupied, key: key, value: value}
			t.size++
			return true
		}
		if cell.state == slotDeleted {
			if firstDeleted == -1 {
				firstDeleted = index
			}
		} else if cell.key == key {
			cell.value = value
			return false
		}
	}

	if firstDeleted != -1 {
		t.cells[firstDeleted] = hashEntry{state: slotOccupied, key: key, value: value}
		t.size++
		return true
	}
	return false
}

func (t *LinearProbingHashTable) Find(key int) (string, bool) {
	capLen := len(t.cells)
	start := positiveModulo(key, capLen)

	for attempt := 0; attempt < capLen; attempt++ {
		index := (start + attempt) % capLen
		t.probes++
		cell := t.cells[index]
		if cell.state == slotEmpty {
			return "", false
		}
		if cell.state == slotOccupied && cell.key == key {
			return cell.value, true
		}
	}
	return "", false
}

func (t *LinearProbingHashTable) Remove(key int) bool {
	capLen := len(t.cells)
	start := positiveModulo(key, capLen)

	for attempt := 0; attempt < capLen; attempt++ {
		index := (start + attempt) % capLen
		t.probes++
		cell := &t.cells[index]
		if cell.state == slotEmpty {
			return false
		}
		if cell.state == slotOccupied && cell.key == key {
			cell.state = slotDeleted
			cell.value = ""
			t.size--
			return true
		}
	}
	return false
}

func (t *LinearProbingHashTable) Size() int { return t.size }

func (t *LinearProbingHashTable) Capacity() int { return len(t.cells) }

func (t *LinearProbingHashTable) Empty() bool { return t.size == 0 }

func (t *LinearProbingHashTable) Probes() int { return t.probes }

func (t *LinearProbingHashTable) ResetProbes() { t.probes = 0 }

func (t *LinearProbingHashTable) Clear() {
	t.cells = make([]hashEntry, len(t.cells))
	t.size = 0
	t.probes = 0
}

func (t *LinearProbingHashTable) String() string {
	return formatHashCells(t.cells)
}

func (t *LinearProbingHashTable) SaveText(filename string) error {
	return savePairsText(filename, len(t.cells), collectPairs(t.cells, t.size))
}

func (t *LinearProbingHashTable) LoadText(filename string) error {
	capacity, items, err := loadPairsText(filename)
	if err != nil {
		return err
	}
	t.cells = make([]hashEntry, capacity)
	t.size = 0
	t.probes = 0
	for _, item := range items {
		t.Insert(item.key, item.value)
	}
	return nil
}

func (t *LinearProbingHashTable) SaveBinary(filename string) error {
	return savePairsBinary(filename, len(t.cells), collectPairs(t.cells, t.size))
}

func (t *LinearProbingHashTable) LoadBinary(filename string) error {
	capacity, items, err := loadPairsBinary(filename)
	if err != nil {
		return err
	}
	t.cells = make([]hashEntry, capacity)
	t.size = 0
	t.probes = 0
	for _, item := range items {
		t.Insert(item.key, item.value)
	}
	return nil
}

//двойное хеширование
type DoubleHashingHashTable struct {
	cells  []hashEntry
	size   int
	probes int
}

func NewDoubleHashingHashTable(capacity int) *DoubleHashingHashTable {
	if capacity < 3 {
		capacity = 3
	}
	return &DoubleHashingHashTable{cells: make([]hashEntry, nextPrime(capacity))}
}

func (t *DoubleHashingHashTable) secondHash(key int) int {
	return 1 + positiveModulo(key*37+17, len(t.cells)-1)
}

func (t *DoubleHashingHashTable) Insert(key int, value string) bool {
	capLen := len(t.cells)
	start := positiveModulo(key, capLen)
	step := t.secondHash(key)
	firstDeleted := -1

	for attempt := 0; attempt < capLen; attempt++ {
		index := (start + attempt*step) % capLen
		t.probes++
		cell := &t.cells[index]
		if cell.state == slotEmpty {
			target := index
			if firstDeleted != -1 {
				target = firstDeleted
			}
			t.cells[target] = hashEntry{state: slotOccupied, key: key, value: value}
			t.size++
			return true
		}
		if cell.state == slotDeleted {
			if firstDeleted == -1 {
				firstDeleted = index
			}
		} else if cell.key == key {
			cell.value = value
			return false
		}
	}

	if firstDeleted != -1 {
		t.cells[firstDeleted] = hashEntry{state: slotOccupied, key: key, value: value}
		t.size++
		return true
	}
	return false
}

func (t *DoubleHashingHashTable) Find(key int) (string, bool) {
	capLen := len(t.cells)
	start := positiveModulo(key, capLen)
	step := t.secondHash(key)

	for attempt := 0; attempt < capLen; attempt++ {
		index := (start + attempt*step) % capLen
		t.probes++
		cell := t.cells[index]
		if cell.state == slotEmpty {
			return "", false
		}
		if cell.state == slotOccupied && cell.key == key {
			return cell.value, true
		}
	}
	return "", false
}

func (t *DoubleHashingHashTable) Remove(key int) bool {
	capLen := len(t.cells)
	start := positiveModulo(key, capLen)
	step := t.secondHash(key)

	for attempt := 0; attempt < capLen; attempt++ {
		index := (start + attempt*step) % capLen
		t.probes++
		cell := &t.cells[index]
		if cell.state == slotEmpty {
			return false
		}
		if cell.state == slotOccupied && cell.key == key {
			cell.state = slotDeleted
			cell.value = ""
			t.size--
			return true
		}
	}
	return false
}

func (t *DoubleHashingHashTable) Size() int { return t.size }

func (t *DoubleHashingHashTable) Capacity() int { return len(t.cells) }

func (t *DoubleHashingHashTable) Empty() bool { return t.size == 0 }

func (t *DoubleHashingHashTable) Probes() int { return t.probes }

func (t *DoubleHashingHashTable) ResetProbes() { t.probes = 0 }

func (t *DoubleHashingHashTable) Clear() {
	t.cells = make([]hashEntry, len(t.cells))
	t.size = 0
	t.probes = 0
}

func (t *DoubleHashingHashTable) String() string {
	return formatHashCells(t.cells)
}

func (t *DoubleHashingHashTable) SaveText(filename string) error {
	return savePairsText(filename, len(t.cells), collectPairs(t.cells, t.size))
}

func (t *DoubleHashingHashTable) LoadText(filename string) error {
	capacity, items, err := loadPairsText(filename)
	if err != nil {
		return err
	}
	if capacity < 3 {
		capacity = 3
	}
	t.cells = make([]hashEntry, nextPrime(capacity))
	t.size = 0
	t.probes = 0
	for _, item := range items {
		t.Insert(item.key, item.value)
	}
	return nil
}

func (t *DoubleHashingHashTable) SaveBinary(filename string) error {
	return savePairsBinary(filename, len(t.cells), collectPairs(t.cells, t.size))
}

func (t *DoubleHashingHashTable) LoadBinary(filename string) error {
	capacity, items, err := loadPairsBinary(filename)
	if err != nil {
		return err
	}
	if capacity < 3 {
		capacity = 3
	}
	t.cells = make([]hashEntry, nextPrime(capacity))
	t.size = 0
	t.probes = 0
	for _, item := range items {
		t.Insert(item.key, item.value)
	}
	return nil
}
