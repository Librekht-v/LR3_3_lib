package main

import (
	"fmt"
	"path/filepath"

	"github.com/Librekht-v/LR3_3_lib/go/structures"
)

func main() {
	// демонстрация работы структур данных на языке go
	arr := structures.NewArray()
	arr.PushBack("alpha")
	arr.PushBack("gamma")
	_ = arr.Insert(1, "beta")
	fmt.Println("Array:", arr.String())

	sList := structures.NewSinglyLinkedList()
	sList.PushHead("first")
	sList.PushTail("third")
	_ = sList.InsertBefore("third", "second")
	fmt.Println("SinglyLinkedList:", sList.String())

	dList := structures.NewDoublyLinkedList()
	dList.PushTail("one")
	dList.PushTail("two")
	dList.PushHead("zero")
	fmt.Println("DoublyLinkedList:", dList.String())

	stack := structures.NewStack()
	stack.Push("10")
	stack.Push("20")
	topVal, _ := stack.Top()
	fmt.Printf("Stack: %s (top=%s)\n", stack.String(), topVal)

	queue := structures.NewQueue()
	queue.Push("10")
	queue.Push("20")
	frontVal, _ := queue.Front()
	fmt.Printf("Queue: %s (front=%s)\n", queue.String(), frontVal)

	linHash := structures.NewLinearProbingHashTable(11)
	linHash.Insert(1, "one")
	linHash.Insert(12, "twelve")
	fmt.Println("LinearProbingHashTable:", linHash.String())

	dblHash := structures.NewDoubleHashingHashTable(11)
	dblHash.Insert(5, "five")
	dblHash.Insert(16, "sixteen")
	fmt.Println("DoubleHashingHashTable:", dblHash.String())

	tree := structures.NewCompleteBinaryTree()
	for i := 1; i <= 7; i++ {
		tree.Insert(fmt.Sprintf("%d", i))
	}
	fmt.Printf("CompleteBinaryTree: %s (isComplete=%v)\n", tree.String(), tree.IsComplete())

	// демонстрация текстовой и бинарной сериализации
	fmt.Println("\n--- Сериализация и десериализация ---")
	textPath := filepath.Join("/tmp", "lr3_go_arr.txt")
	binPath := filepath.Join("/tmp", "lr3_go_arr.bin")
	_ = arr.SaveText(textPath)
	_ = arr.SaveBinary(binPath)

	arrText := structures.NewArray()
	if err := arrText.LoadText(textPath); err == nil {
		fmt.Println("Array text reload:", arrText.String())
	}
	arrBin := structures.NewArray()
	if err := arrBin.LoadBinary(binPath); err == nil {
		fmt.Println("Array binary reload:", arrBin.String())
	}

	hashTextPath := filepath.Join("/tmp", "lr3_go_hash.txt")
	hashBinPath := filepath.Join("/tmp", "lr3_go_hash.bin")
	_ = dblHash.SaveText(hashTextPath)
	_ = dblHash.SaveBinary(hashBinPath)

	hashText := structures.NewDoubleHashingHashTable(5)
	if err := hashText.LoadText(hashTextPath); err == nil {
		fmt.Println("DoubleHash text reload:", hashText.String())
	}
	hashBin := structures.NewDoubleHashingHashTable(5)
	if err := hashBin.LoadBinary(hashBinPath); err == nil {
		fmt.Println("DoubleHash binary reload:", hashBin.String())
	}
}
