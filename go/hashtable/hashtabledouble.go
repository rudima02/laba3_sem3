package hashtable

import (
	"bufio"
	"encoding/binary"
	"errors"
	"io"
	"os"
	"strconv"
	"strings"
)

const loadFactor = 0.75

type hashEntry struct {
	Key     int
	Value   int
	Deleted bool
}

type HashTableDouble struct {
	Capacity int
	Size     int
	Table    []*hashEntry
}

func NewHashTable(cap int) *HashTableDouble {
	if cap <= 1 {
		cap = 3
	}
	return &HashTableDouble{
		Capacity: cap,
		Size:     0,
		Table:    make([]*hashEntry, cap),
	}
}


func (ht *HashTableDouble) hashPrimary(key int) int {
	f := float32(key) * 0.6180339887
	if f < 0 {
		f = -f
	}
	return int((f - float32(int(f))) * float32(ht.Capacity))
}

func (ht *HashTableDouble) hashSecondary(key int) int {
	return (key % (ht.Capacity - 1)) + 1
}

func (ht *HashTableDouble) rehash() {
	old := ht.Table
	oldCap := ht.Capacity

	ht.Capacity = ht.Capacity*2 + 1
	for !isPrime(ht.Capacity) {
		ht.Capacity += 2
	}

	ht.Table = make([]*hashEntry, ht.Capacity)
	ht.Size = 0

	for _, e := range old {
		if e != nil && !e.Deleted {
			ht.Insert(e.Key, e.Value)
		}
	}
}

func isPrime(n int) bool {
	if n < 2 {
		return false
	}
	for i := 3; i*i <= n; i += 2 {
		if n%i == 0 {
			return false
		}
	}
	return true
}

func (ht *HashTableDouble) Insert(key, value int) {
	if float32(ht.Size)/float32(ht.Capacity) > loadFactor {
		ht.rehash()
	}

	h1 := ht.hashPrimary(key)
	h2 := ht.hashSecondary(key)

	for i := 0; i < ht.Capacity; i++ {
		idx := (h1 + i*h2) % ht.Capacity
		slot := ht.Table[idx]

		if slot == nil || slot.Deleted {
			ht.Table[idx] = &hashEntry{Key: key, Value: value, Deleted: false}
			ht.Size++
			return
		}

		if slot.Key == key {
			slot.Value = value
			slot.Deleted = false
			return
		}
	}

	ht.rehash()
	ht.Insert(key, value)
}

func (ht *HashTableDouble) Remove(key int) bool {
	h1 := ht.hashPrimary(key)
	h2 := ht.hashSecondary(key)

	for i := 0; i < ht.Capacity; i++ {
		idx := (h1 + i*h2) % ht.Capacity
		slot := ht.Table[idx]

		if slot == nil {
			return false
		}
		if slot.Key == key && !slot.Deleted {
			slot.Deleted = true
			return true
		}
	}
	return false
}

func (ht *HashTableDouble) Contains(key int) bool {
	h1 := ht.hashPrimary(key)
	h2 := ht.hashSecondary(key)

	for i := 0; i < ht.Capacity; i++ {
		idx := (h1 + i*h2) % ht.Capacity
		slot := ht.Table[idx]

		if slot == nil {
			return false
		}
		if slot.Key == key {
			return !slot.Deleted
		}
	}
	return false
}

func (ht *HashTableDouble) Get(key int) (int, error) {
	h1 := ht.hashPrimary(key)
	h2 := ht.hashSecondary(key)

	for i := 0; i < ht.Capacity; i++ {
		idx := (h1 + i*h2) % ht.Capacity
		slot := ht.Table[idx]

		if slot == nil {
			return 0, errors.New("not found")
		}
		if slot.Key == key {
			if slot.Deleted {
				return 0, errors.New("deleted")
			}
			return slot.Value, nil
		}
	}
	return 0, errors.New("not found")
}

func (ht *HashTableDouble) ToString() string {
	var sb strings.Builder
	for _, slot := range ht.Table {
		if slot != nil && !slot.Deleted {
			sb.WriteString(strconv.Itoa(slot.Key))
			sb.WriteString(" : ")
			sb.WriteString(strconv.Itoa(slot.Value))
			sb.WriteString("\n")
		}
	}
	return sb.String()
}

func (ht *HashTableDouble) WriteToFile(path string) error {
	file, err := os.Create(path)
	if err != nil {
		return err
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	for _, slot := range ht.Table {
		if slot != nil && !slot.Deleted {
			writer.WriteString(strconv.Itoa(slot.Key) + ":" + strconv.Itoa(slot.Value) + " ")
		}
	}
	return writer.Flush()
}

func (ht *HashTableDouble) WriteToFileBinary(path string) error {
	file, err := os.Create(path)
	if err != nil {
		return err
	}
	defer file.Close()

	for _, slot := range ht.Table {
		if slot != nil && !slot.Deleted {
			binary.Write(file, binary.LittleEndian, int32(slot.Key))
			binary.Write(file, binary.LittleEndian, int32(slot.Value))
		}
	}
	return nil
}

func ReadHashTableFromFile(path string) (*HashTableDouble, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer file.Close()

	scanner := bufio.NewScanner(file)
	scanner.Split(bufio.ScanWords)
	ht := NewHashTable(3)

	for scanner.Scan() {
		parts := strings.Split(scanner.Text(), ":")
		if len(parts) != 2 {
			return nil, errors.New("bad file")
		}
		key, err1 := strconv.Atoi(parts[0])
		val, err2 := strconv.Atoi(parts[1])
		if err1 != nil || err2 != nil {
			return nil, errors.New("bad file")
		}
		ht.Insert(key, val)
	}
	return ht, nil
}

func ReadHashTableFromFileBinary(path string) (*HashTableDouble, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer file.Close()

	ht := NewHashTable(3)
	for {
		var key int32
		var val int32

		if err := binary.Read(file, binary.LittleEndian, &key); err != nil {
			if err == io.EOF {
				break
			}
			return nil, err
		}
		if err := binary.Read(file, binary.LittleEndian, &val); err != nil {
			return nil, err
		}
		ht.Insert(int(key), int(val))
	}
	return ht, nil
}
