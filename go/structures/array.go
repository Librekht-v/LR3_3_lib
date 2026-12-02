package structures

import (
	"bufio"
	"encoding/binary"
	"errors"
	"fmt"
	"os"
	"strconv"
	"strings"
)

const arrayBlockCap = 64

type arrayBlock struct {
	items [arrayBlockCap]string
	next  *arrayBlock
}

//самописный массив без слайсов и map
type Array struct {
	head *arrayBlock
	tail *arrayBlock
	size int
}

func NewArray() *Array {
	return &Array{}
}

func (a *Array) cellAt(index int) (*arrayBlock, int) {
	step := index / arrayBlockCap
	offset := index % arrayBlockCap
	if a.tail != nil && step == (a.size-1)/arrayBlockCap {
		return a.tail, offset
	}
	block := a.head
	for i := 0; i < step; i++ {
		block = block.next
	}
	return block, offset
}

func (a *Array) PushBack(value string) {
	offset := a.size % arrayBlockCap
	if offset == 0 {
		block := &arrayBlock{}
		if a.tail == nil {
			a.head = block
		} else {
			a.tail.next = block
		}
		a.tail = block
	}
	a.tail.items[offset] = value
	a.size++
}

func (a *Array) Insert(index int, value string) error {
	if index < 0 || index > a.size {
		return errors.New("индекс массива вне диапазона")
	}
	if index == a.size {
		a.PushBack(value)
		return nil
	}
	a.PushBack("")
	block, offset := a.cellAt(index)
	carry := value
	rem := a.size - index
	for rem > 0 {
		cur := block.items[offset]
		block.items[offset] = carry
		carry = cur
		rem--
		offset++
		if offset == arrayBlockCap {
			block = block.next
			offset = 0
		}
	}
	return nil
}

func (a *Array) Get(index int) (string, error) {
	if index < 0 || index >= a.size {
		return "", errors.New("индекс массива вне диапазона")
	}
	block, offset := a.cellAt(index)
	return block.items[offset], nil
}

func (a *Array) RemoveAt(index int) (string, error) {
	if index < 0 || index >= a.size {
		return "", errors.New("индекс массива вне диапазона")
	}
	block, offset := a.cellAt(index)
	removed := block.items[offset]
	for i := index; i+1 < a.size; i++ {
		nextBlock := block
		nextOffset := offset + 1
		if nextOffset == arrayBlockCap {
			nextBlock = block.next
			nextOffset = 0
		}
		block.items[offset] = nextBlock.items[nextOffset]
		block = nextBlock
		offset = nextOffset
	}
	block.items[offset] = ""
	a.size--
	//убираем пустой хвост
	if a.size == 0 {
		a.head = nil
		a.tail = nil
	} else if a.size%arrayBlockCap == 0 {
		cur := a.head
		for cur.next != a.tail {
			cur = cur.next
		}
		cur.next = nil
		a.tail = cur
	}
	return removed, nil
}

func (a *Array) Set(index int, value string) error {
	if index < 0 || index >= a.size {
		return errors.New("индекс массива вне диапазона")
	}
	block, offset := a.cellAt(index)
	block.items[offset] = value
	return nil
}

func (a *Array) Length() int {
	return a.size
}

func (a *Array) Empty() bool {
	return a.size == 0
}

func (a *Array) Clear() {
	a.head = nil
	a.tail = nil
	a.size = 0
}

func (a *Array) String() string {
	var out strings.Builder
	out.WriteByte('[')
	block := a.head
	offset := 0
	for i := 0; i < a.size; i++ {
		if i != 0 {
			out.WriteString(", ")
		}
		out.WriteString(block.items[offset])
		offset++
		if offset == arrayBlockCap {
			block = block.next
			offset = 0
		}
	}
	out.WriteByte(']')
	return out.String()
}

func (a *Array) SaveText(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer func() { _ = file.Close() }()

	writer := bufio.NewWriter(file)
	if _, err := fmt.Fprintf(writer, "%d\n", a.size); err != nil {
		return err
	}
	block := a.head
	offset := 0
	for i := 0; i < a.size; i++ {
		if _, err := fmt.Fprintln(writer, escapeLine(block.items[offset])); err != nil {
			return err
		}
		offset++
		if offset == arrayBlockCap {
			block = block.next
			offset = 0
		}
	}
	return writer.Flush()
}

func (a *Array) LoadText(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return err
	}
	defer func() { _ = file.Close() }()

	scanner := bufio.NewScanner(file)
	if !scanner.Scan() {
		return errors.New("пустой текстовый файл")
	}
	count, err := strconv.Atoi(scanner.Text())
	if err != nil || count < 0 || count > maxCollectionSize {
		return errors.New("некорректный заголовок файла")
	}
	loaded := NewArray()
	for i := 0; i < count; i++ {
		if !scanner.Scan() {
			return errors.New("неожиданный конец текстового файла")
		}
		loaded.PushBack(unescapeLine(scanner.Text()))
	}
	if err := scanner.Err(); err != nil {
		return err
	}
	*a = *loaded
	return nil
}

func (a *Array) SaveBinary(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer func() { _ = file.Close() }()

	count := uint64(a.size)
	if err := binary.Write(file, binary.LittleEndian, count); err != nil {
		return err
	}
	block := a.head
	offset := 0
	for i := 0; i < a.size; i++ {
		if err := writeBinaryString(file, block.items[offset]); err != nil {
			return err
		}
		offset++
		if offset == arrayBlockCap {
			block = block.next
			offset = 0
		}
	}
	return nil
}

func (a *Array) LoadBinary(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return err
	}
	defer func() { _ = file.Close() }()

	var count uint64
	if err := binary.Read(file, binary.LittleEndian, &count); err != nil {
		return err
	}
	if count > maxCollectionSize {
		return errors.New("некорректное число элементов")
	}
	loaded := NewArray()
	for i := uint64(0); i < count; i++ {
		val, err := readBinaryString(file)
		if err != nil {
			return err
		}
		loaded.PushBack(val)
	}
	*a = *loaded
	return nil
}
