package list

import (
	"bufio"
	"encoding/binary"
	"io"
	"os"
)

type Node struct {
	Value string
	Next  *Node
	Prev  *Node
}

type DoublyLinkedList struct {
	Head *Node
	Tail *Node
}

func (dll *DoublyLinkedList) AddHead(val string) {
	node := &Node{Value: val}
	if dll.Head == nil {
		dll.Head = node
		dll.Tail = node
		return
	}
	node.Next = dll.Head
	dll.Head.Prev = node
	dll.Head = node
}

func (dll *DoublyLinkedList) AddTail(val string) {
	node := &Node{Value: val}
	if dll.Tail == nil {
		dll.Head = node
		dll.Tail = node
		return
	}
	node.Prev = dll.Tail
	dll.Tail.Next = node
	dll.Tail = node
}

func (dll *DoublyLinkedList) Insert(val string, index int) {
	if index <= 0 {
		dll.AddHead(val)
		return
	}

	curr := dll.Head
	for i := 0; i < index-1 && curr != nil; i++ {
		curr = curr.Next
	}
	if curr == nil || curr == dll.Tail {
		dll.AddTail(val)
		return
	}

	node := &Node{Value: val}
	node.Next = curr.Next
	node.Prev = curr
	curr.Next.Prev = node
	curr.Next = node
}

func (dll *DoublyLinkedList) RemoveHead() bool {
	if dll.Head == nil {
		return false
	}
	if dll.Head == dll.Tail {
		dll.Head = nil
		dll.Tail = nil
		return true
	}
	dll.Head = dll.Head.Next
	dll.Head.Prev = nil
	return true
}

func (dll *DoublyLinkedList) RemoveTail() bool {
	if dll.Tail == nil {
		return false
	}
	if dll.Head == dll.Tail {
		dll.Head = nil
		dll.Tail = nil
		return true
	}
	dll.Tail = dll.Tail.Prev
	dll.Tail.Next = nil
	return true
}

func (dll *DoublyLinkedList) Remove(index int) bool {
	if index == 0 {
		return dll.RemoveHead()
	}

	curr := dll.Head
	for i := 0; i < index-1 && curr != nil; i++ {
		curr = curr.Next
	}
	if curr == nil || curr.Next == nil {
		return false
	}
	if curr.Next == dll.Tail {
		return dll.RemoveTail()
	}

	toDelete := curr.Next
	curr.Next = toDelete.Next
	toDelete.Next.Prev = curr
	return true
}

func (dll *DoublyLinkedList) Find(value string, num int) *Node {
	if num < 1 {
		return nil
	}
	curr := dll.Head
	count := 1
	for curr != nil {
		if curr.Value == value {
			if count == num {
				return curr
			}
			count++
		}
		curr = curr.Next
	}
	return nil
}

func (dll *DoublyLinkedList) RemoveValue(value string, num int) bool {
	if num < 1 {
		return false
	}
	curr := dll.Head
	count := 1
	for curr != nil {
		if curr.Value == value {
			if count == num {
				if curr == dll.Head {
					return dll.RemoveHead()
				} else if curr == dll.Tail {
					return dll.RemoveTail()
				} else {
					curr.Prev.Next = curr.Next
					curr.Next.Prev = curr.Prev
					return true
				}
			}
			count++
		}
		curr = curr.Next
	}
	return false
}

func (dll *DoublyLinkedList) PrintFromHead() string {
	curr := dll.Head
	if curr == nil {
		return ""
	}
	result := ""
	for curr != nil {
		result += curr.Value
		if curr.Next != nil {
			result += " "
		}
		curr = curr.Next
	}
	return result
}

func (dll *DoublyLinkedList) PrintFromTail() string {
	curr := dll.Tail
	if curr == nil {
		return ""
	}
	result := ""
	for curr != nil {
		result += curr.Value
		if curr.Prev != nil {
			result += " "
		}
		curr = curr.Prev
	}
	return result
}

func ReadListFromFile(path string) (*DoublyLinkedList, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer file.Close()

	dll := &DoublyLinkedList{}
	scanner := bufio.NewScanner(file)
	scanner.Split(bufio.ScanWords)
	for scanner.Scan() {
		dll.AddTail(scanner.Text())
	}
	return dll, nil
}

func ReadListFromFileBinary(path string) (*DoublyLinkedList, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer file.Close()

	dll := &DoublyLinkedList{}
	var strSize int32
	for {
		if err := binary.Read(file, binary.LittleEndian, &strSize); err != nil {
			if err == io.EOF {
				break
			}
			return nil, err
		}
		buf := make([]byte, strSize)
		n, err := file.Read(buf)
		if n != int(strSize) || err != nil {
			return nil, err
		}
		dll.AddTail(string(buf))
	}
	return dll, nil
}

func (dll *DoublyLinkedList) WriteToFile(path string) error {
	file, err := os.Create(path)
	if err != nil {
		return err
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	writer.WriteString(dll.PrintFromHead())
	return writer.Flush()
}

func (dll *DoublyLinkedList) WriteToFileBinary(path string) error {
	file, err := os.Create(path)
	if err != nil {
		return err
	}
	defer file.Close()

	curr := dll.Head
	for curr != nil {
		binary.Write(file, binary.LittleEndian, int32(len(curr.Value)))
		file.Write([]byte(curr.Value))
		curr = curr.Next
	}
	return nil
}
