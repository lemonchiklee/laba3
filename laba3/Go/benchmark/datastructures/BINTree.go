package datastructures

import (
	"encoding/binary"
	"encoding/json"
	"fmt"
	"io"
	"os"
)

type TNode struct {
	data   int
	left   *TNode
	right  *TNode
	height int
}

type BINTree struct {
	root *TNode
}

func NewBINTree() *BINTree {
	return &BINTree{root: nil}
}

func (t *BINTree) insertNode(node *TNode, value int) *TNode {
	if node == nil {
		return &TNode{data: value, left: nil, right: nil, height: 1}
	}

	if value < node.data {
		node.left = t.insertNode(node.left, value)
	} else if value > node.data {
		node.right = t.insertNode(node.right, value)
	}
	return node
}

func (t *BINTree) findMinValueNode(node *TNode) *TNode {
	current := node
	for current != nil && current.left != nil {
		current = current.left
	}
	return current
}

func (t *BINTree) deleteNode(root *TNode, value int, deleted *bool) *TNode {
	if root == nil {
		return root
	}

	if value < root.data {
		root.left = t.deleteNode(root.left, value, deleted)
	} else if value > root.data {
		root.right = t.deleteNode(root.right, value, deleted)
	} else {
		*deleted = true
		if root.left == nil {
			temp := root.right
			return temp
		} else if root.right == nil {
			temp := root.left
			return temp
		}
		temp := t.findMinValueNode(root.right)
		root.data = temp.data
		root.right = t.deleteNode(root.right, temp.data, deleted)
	}
	return root
}

func (t *BINTree) findNode(node *TNode, value int) *TNode {
	if node == nil || node.data == value {
		return node
	}
	if value < node.data {
		return t.findNode(node.left, value)
	}
	return t.findNode(node.right, value)
}

func (t *BINTree) printBSTRecursive(root *TNode, space int) {
	const COUNT = 10
	if root == nil {
		return
	}

	space += COUNT

	t.printBSTRecursive(root.right, space)

	fmt.Println()
	for i := COUNT; i < space; i++ {
		fmt.Print(" ")
	}
	fmt.Println(root.data)

	t.printBSTRecursive(root.left, space)
}

func (t *BINTree) destroyTree(node *TNode) {
	if node != nil {
		t.destroyTree(node.left)
		t.destroyTree(node.right)
		node = nil
	}
}

func (t *BINTree) Insert(value int) {
	t.root = t.insertNode(t.root, value)
}

func (t *BINTree) Remove(value int) bool {
	deleted := false
	t.root = t.deleteNode(t.root, value, &deleted)
	return deleted
}

func (t *BINTree) Find(value int) bool {
	return t.findNode(t.root, value) != nil
}

func (t *BINTree) Print() {
	if t.root == nil {
		fmt.Println("(empty tree)")
	} else {
		t.printBSTRecursive(t.root, 0)
	}
}

func (t *BINTree) Destroy() {
	t.destroyTree(t.root)
	t.root = nil
}

// Binary Serialization
func (t *BINTree) serializeHelper(node *TNode, file *os.File) error {
	if node == nil {
		nullMarker := int32(-1)
		return binary.Write(file, binary.LittleEndian, nullMarker)
	}

	if err := binary.Write(file, binary.LittleEndian, int32(node.data)); err != nil {
		return err
	}
	if err := t.serializeHelper(node.left, file); err != nil {
		return err
	}
	return t.serializeHelper(node.right, file)
}

func (t *BINTree) max(a, b int) int {
	if a > b {
		return a
	}
	return b
}

func (t *BINTree) height(n *TNode) int {
	if n == nil {
		return 0
	}
	return n.height
}

func (t *BINTree) deserializeHelper(file *os.File) (*TNode, error) {
	var data int32
	if err := binary.Read(file, binary.LittleEndian, &data); err != nil {
		if err == io.EOF {
			return nil, err
		}
		return nil, err
	}

	if data == -1 {
		return nil, nil
	}

	node := &TNode{data: int(data), left: nil, right: nil, height: 1}

	left, err := t.deserializeHelper(file)
	if err != nil && err != io.EOF {
		return nil, err
	}
	node.left = left

	right, err := t.deserializeHelper(file)
	if err != nil && err != io.EOF {
		return nil, err
	}
	node.right = right

	node.height = 1 + t.max(t.height(node.left), t.height(node.right))
	return node, nil
}

func (t *BINTree) Serialize(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return fmt.Errorf("cannot open file for writing: %w", err)
	}
	defer file.Close()

	return t.serializeHelper(t.root, file)
}

func (t *BINTree) Deserialize(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return fmt.Errorf("cannot open file for reading: %w", err)
	}
	defer file.Close()

	t.destroyTree(t.root)
	root, err := t.deserializeHelper(file)
	if err != nil && err != io.EOF {
		return err
	}
	t.root = root
	return nil
}

// JSON Serialization
type binTreeJSON struct {
	Keys []int `json:"keys"`
}

func (t *BINTree) collectKeys(node *TNode, keys *[]int) {
	if node != nil {
		t.collectKeys(node.left, keys)
		*keys = append(*keys, node.data)
		t.collectKeys(node.right, keys)
	}
}

func (t *BINTree) SerializeJSON(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return fmt.Errorf("cannot open file for writing: %w", err)
	}
	defer file.Close()

	keys := make([]int, 0)
	t.collectKeys(t.root, &keys)

	treeData := binTreeJSON{Keys: keys}
	encoder := json.NewEncoder(file)
	encoder.SetIndent("", "  ")
	return encoder.Encode(treeData)
}

func (t *BINTree) DeserializeJSON(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return fmt.Errorf("cannot open file for reading: %w", err)
	}
	defer file.Close()

	t.destroyTree(t.root)
	t.root = nil

	var treeData binTreeJSON
	decoder := json.NewDecoder(file)
	if err := decoder.Decode(&treeData); err != nil {
		return err
	}

	for _, key := range treeData.Keys {
		t.Insert(key)
	}
	return nil
}
