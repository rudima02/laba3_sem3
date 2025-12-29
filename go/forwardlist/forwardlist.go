package forwardlist

import (
	"bufio"
	"encoding/binary"
	"io"
	"os"
)

type ForwardListNode struct {
	Key  string
	Next *ForwardListNode
}

type ForwardList struct {
	Head *ForwardListNode
}

func (fl *ForwardList) AddHead(key string) {
	fl.Head = &ForwardListNode{
		Key:  key,
		Next: fl.Head,
	}
}

func (fl *ForwardList) AddTail(key string) {
	newNode := &ForwardListNode{Key: key}

	if fl.Head == nil {
		fl.Head = newNode
		return
	}

	cur := fl.Head
	for cur.Next != nil {
		cur = cur.Next
	}
	cur.Next = newNode
}

func (fl *ForwardList) Insert(key string, index int) {
	if index <= 0 {
		fl.AddHead(key)
		return
	}

	prev := fl.Head
	for i := 1; i < index && prev != nil; i++ {
		prev = prev.Next
	}
	if prev == nil {
		return
	}

	prev.Next = &ForwardListNode{
		Key:  key,
		Next: prev.Next,
	}
}

func (fl *ForwardList) RemoveHead() bool {
	if fl.Head == nil {
		return false
	}
	fl.Head = fl.Head.Next
	return true
}

func (fl *ForwardList) RemoveTail() bool {
	if fl.Head == nil {
		return false
	}
	if fl.Head.Next == nil {
		return fl.RemoveHead()
	}

	cur := fl.Head
	for cur.Next.Next != nil {
		cur = cur.Next
	}
	cur.Next = nil
	return true
}

func (fl *ForwardList) Remove(index int) bool {
	if index < 0 || fl.Head == nil {
		return false
	}
	if index == 0 {
		return fl.RemoveHead()
	}

	prev := fl.Head
	for i := 1; i < index && prev.Next != nil; i++ {
		prev = prev.Next
	}
	if prev.Next == nil {
		return false
	}

	prev.Next = prev.Next.Next
	return true
}

func (fl *ForwardList) Find(key string, num int) *ForwardListNode {
	if num < 1 {
		return nil
	}

	count := 0
	for node := fl.Head; node != nil; node = node.Next {
		if node.Key == key {
			count++
			if count == num {
				return node
			}
		}
	}
	return nil
}

func (fl *ForwardList) RemoveKey(key string, num int) bool {
	if num < 1 || fl.Head == nil {
		return false
	}

	if fl.Head.Key == key {
		if num == 1 {
			return fl.RemoveHead()
		}
		num--
	}

	prev := fl.Head
	for prev.Next != nil {
		if prev.Next.Key == key {
			num--
			if num == 0 {
				prev.Next = prev.Next.Next
				return true
			}
		}
		prev = prev.Next
	}
	return false
}

func (fl *ForwardList) PrintFromHead() string {
	if fl.Head == nil {
		return ""
	}

	res := fl.Head.Key
	for n := fl.Head.Next; n != nil; n = n.Next {
		res += " " + n.Key
	}
	return res
}

func printFromTail(node *ForwardListNode, out *string) {
	if node == nil {
		return
	}
	printFromTail(node.Next, out)
	*out += node.Key + " "
}

func (fl *ForwardList) PrintFromTail() string {
	result := ""
	printFromTail(fl.Head, &result)
	return result
}

func ReadForwardListFromFile(path string) (*ForwardList, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer file.Close()

	fl := &ForwardList{}
	scanner := bufio.NewScanner(file)
	scanner.Split(bufio.ScanWords)

	var tail *ForwardListNode
	for scanner.Scan() {
		node := &ForwardListNode{Key: scanner.Text()}
		if fl.Head == nil {
			fl.Head = node
			tail = node
		} else {
			tail.Next = node
			tail = node
		}
	}

	return fl, nil
}

func ReadForwardListFromFileBinary(path string) (*ForwardList, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer file.Close()

	fl := &ForwardList{}
	var tail *ForwardListNode

	for {
		var size int32
		if err := binary.Read(file, binary.LittleEndian, &size); err != nil {
			if err == io.EOF {
				break
			}
			return nil, err
		}

		buf := make([]byte, size)
		if _, err := io.ReadFull(file, buf); err != nil {
			return nil, err
		}

		node := &ForwardListNode{Key: string(buf)}
		if fl.Head == nil {
			fl.Head = node
			tail = node
		} else {
			tail.Next = node
			tail = node
		}
	}

	return fl, nil
}

func (fl *ForwardList) WriteToFile(path string) error {
	file, err := os.Create(path)
	if err != nil {
		return err
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	_, err = writer.WriteString(fl.PrintFromHead())
	if err != nil {
		return err
	}
	return writer.Flush()
}

func (fl *ForwardList) WriteToFileBinary(path string) error {
	file, err := os.Create(path)
	if err != nil {
		return err
	}
	defer file.Close()

	for node := fl.Head; node != nil; node = node.Next {
		if err := binary.Write(file, binary.LittleEndian, int32(len(node.Key))); err != nil {
			return err
		}
		if _, err := file.Write([]byte(node.Key)); err != nil {
			return err
		}
	}
	return nil
}
