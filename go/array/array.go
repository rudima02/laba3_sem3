package array

import (
	"bufio"
	"encoding/binary"
	"errors"
	"io"
	"os"
)

type Array struct {
	memorySize int
	size       int
	memory     []string
}

func NewArray() *Array {
	return &Array{
		memorySize: 0,
		size:       0,
		memory:     make([]string, 0),
	}
}

func (a *Array) ensureCapacity() {
	if a.size < a.memorySize {
		return
	}

	newCap := 1
	if a.size > 0 {
		newCap = a.size * 2
	}

	tmp := make([]string, newCap)
	for i := 0; i < a.size; i++ {
		tmp[i] = a.memory[i]
	}

	a.memory = tmp
	a.memorySize = newCap
}

func (a *Array) Add(key string) {
	a.ensureCapacity()
	a.memory[a.size] = key
	a.size++
}

func (a *Array) Insert(key string, index int) {
	if index < 0 || index > a.size {
		return
	}

	a.ensureCapacity()

	for i := a.size; i > index; i-- {
		a.memory[i] = a.memory[i-1]
	}

	a.memory[index] = key
	a.size++
}

func (a *Array) Get(index int) (string, error) {
	if index < 0 || index >= a.size {
		return "", errors.New("out of range")
	}
	return a.memory[index], nil
}

func (a *Array) Remove(index int) {
	if index < 0 || index >= a.size {
		return
	}

	for i := index; i < a.size-1; i++ {
		a.memory[i] = a.memory[i+1]
	}

	a.size--
}

func (a *Array) Change(index int, key string) {
	if index < 0 || index >= a.size {
		return
	}
	a.memory[index] = key
}

func (a *Array) GetSize() int {
	return a.size
}

func (a *Array) ToString() string {
	if a.size == 0 {
		return ""
	}

	result := a.memory[0]
	for i := 1; i < a.size; i++ {
		result += " " + a.memory[i]
	}
	return result
}

func ReadArrayFromFile(path string) (*Array, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer file.Close()

	arr := NewArray()
	scanner := bufio.NewScanner(file)
	scanner.Split(bufio.ScanWords)

	for scanner.Scan() {
		arr.Add(scanner.Text())
	}

	return arr, nil
}

func ReadArrayFromFileBinary(path string) (*Array, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer file.Close()

	arr := NewArray()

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

		arr.Add(string(buf))
	}

	return arr, nil
}

func (a *Array) WriteToFile(path string) error {
	file, err := os.Create(path)
	if err != nil {
		return err
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	_, err = writer.WriteString(a.ToString())
	if err != nil {
		return err
	}

	return writer.Flush()
}

func (a *Array) WriteToFileBinary(path string) error {
	file, err := os.Create(path)
	if err != nil {
		return err
	}
	defer file.Close()

	for i := 0; i < a.size; i++ {
		str := a.memory[i]
		if err := binary.Write(file, binary.LittleEndian, int32(len(str))); err != nil {
			return err
		}
		if _, err := file.Write([]byte(str)); err != nil {
			return err
		}
	}

	return nil
}
