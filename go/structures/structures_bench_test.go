package structures

import (
	"fmt"
	"testing"
)

func BenchmarkArrayPushBack(b *testing.B) {
	for i := 0; i < b.N; i++ {
		arr := NewArray()
		for j := 0; j < 1000; j++ {
			arr.PushBack("item")
		}
	}
}

func BenchmarkSinglyListPushHead(b *testing.B) {
	for i := 0; i < b.N; i++ {
		list := NewSinglyLinkedList()
		for j := 0; j < 1000; j++ {
			list.PushHead("item")
		}
	}
}

func BenchmarkDoublyListPushTail(b *testing.B) {
	for i := 0; i < b.N; i++ {
		list := NewDoublyLinkedList()
		for j := 0; j < 1000; j++ {
			list.PushTail("item")
		}
	}
}

func BenchmarkStackPushPop(b *testing.B) {
	for i := 0; i < b.N; i++ {
		st := NewStack()
		for j := 0; j < 1000; j++ {
			st.Push("val")
		}
		for !st.Empty() {
			_, _ = st.Pop()
		}
	}
}

func BenchmarkQueuePushPop(b *testing.B) {
	for i := 0; i < b.N; i++ {
		q := NewQueue()
		for j := 0; j < 1000; j++ {
			q.Push("val")
		}
		for !q.Empty() {
			_, _ = q.Pop()
		}
	}
}

func BenchmarkCompleteTreeInsert(b *testing.B) {
	for i := 0; i < b.N; i++ {
		tree := NewCompleteBinaryTree()
		for j := 0; j < 1000; j++ {
			tree.Insert("node")
		}
	}
}

func BenchmarkLinearHashInsertFind(b *testing.B) {
	for i := 0; i < b.N; i++ {
		ht := NewLinearProbingHashTable(2003)
		for j := 0; j < 1000; j++ {
			ht.Insert(j*17+3, fmt.Sprintf("v%d", j))
		}
		for j := 0; j < 1000; j++ {
			_, _ = ht.Find(j*17 + 3)
		}
	}
}

func BenchmarkDoubleHashInsertFind(b *testing.B) {
	for i := 0; i < b.N; i++ {
		ht := NewDoubleHashingHashTable(2003)
		for j := 0; j < 1000; j++ {
			ht.Insert(j*17+3, fmt.Sprintf("v%d", j))
		}
		for j := 0; j < 1000; j++ {
			_, _ = ht.Find(j*17 + 3)
		}
	}
}
