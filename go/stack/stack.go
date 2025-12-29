package stack

import (
	"bufio"
	"encoding/binary"
	"errors"
	"io"
	"os"
)

type Node struct {
	Value string
	Prev  *Node
}

type Stack struct {
	Top *Node
}

func (s *Stack) Push(val string) {
	node := &Node{Value: val, Prev: s.Top}
	s.Top = node
}

func (s *Stack) Pop() (string, error) {
	if s.Top == nil {
		return "", errors.New("stack is empty")
	}
	node := s.Top
	s.Top = node.Prev
	return node.Value, nil
}

func (s *Stack) Print() string {
	curr := s.Top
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

func ReadStackFromFile(path string) (*Stack, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer file.Close()

	stack := &Stack{}
	scanner := bufio.NewScanner(file)
	scanner.Split(bufio.ScanWords)
	for scanner.Scan() {
		stack.Push(scanner.Text())
	}
	return stack, nil
}

func ReadStackFromFileBinary(path string) (*Stack, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer file.Close()

	stack := &Stack{}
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
		stack.Push(string(buf))
	}
	return stack, nil
}

func writeRec(writer *bufio.Writer, node *Node) {
	if node == nil {
		return
	}
	writeRec(writer, node.Prev)
	writer.WriteString(node.Value + " ")
}

func (s *Stack) WriteToFile(path string) error {
	file, err := os.Create(path)
	if err != nil {
		return err
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	writeRec(writer, s.Top)
	return writer.Flush()
}

func writeBinaryRec(file *os.File, node *Node) {
	if node == nil {
		return
	}
	writeBinaryRec(file, node.Prev)
	binary.Write(file, binary.LittleEndian, int32(len(node.Value)))
	file.Write([]byte(node.Value))
}

func (s *Stack) WriteToFileBinary(path string) error {
	file, err := os.Create(path)
	if err != nil {
		return err
	}
	defer file.Close()

	writeBinaryRec(file, s.Top)
	return nil
}
