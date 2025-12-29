package queue

import (
	"bufio"
	"encoding/binary"
	"errors"
	"io"
	"os"
)

type Node struct {
	Value string
	Next  *Node
}

type Queue struct {
	Front *Node
	Rear  *Node
}

func (q *Queue) Enqueue(val string) {
	node := &Node{Value: val}
	if q.Rear == nil {
		q.Front = node
		q.Rear = node
		return
	}
	q.Rear.Next = node
	q.Rear = node
}

func (q *Queue) Dequeue() (string, error) {
	if q.Front == nil {
		return "", errors.New("queue is empty")
	}
	node := q.Front
	q.Front = node.Next
	if q.Front == nil {
		q.Rear = nil
	}
	return node.Value, nil
}

func (q *Queue) Print() string {
	curr := q.Front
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

func ReadQueueFromFile(path string) (*Queue, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer file.Close()

	q := &Queue{}
	scanner := bufio.NewScanner(file)
	scanner.Split(bufio.ScanWords)
	for scanner.Scan() {
		q.Enqueue(scanner.Text())
	}
	return q, nil
}

func ReadQueueFromFileBinary(path string) (*Queue, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer file.Close()

	q := &Queue{}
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
		q.Enqueue(string(buf))
	}
	return q, nil
}

func (q *Queue) WriteToFile(path string) error {
	file, err := os.Create(path)
	if err != nil {
		return err
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	writer.WriteString(q.Print())
	return writer.Flush()
}

func (q *Queue) WriteToFileBinary(path string) error {
	file, err := os.Create(path)
	if err != nil {
		return err
	}
	defer file.Close()

	for curr := q.Front; curr != nil; curr = curr.Next {
		binary.Write(file, binary.LittleEndian, int32(len(curr.Value)))
		file.Write([]byte(curr.Value))
	}
	return nil
}
