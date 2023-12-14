#pragma once

#include <iostream>

using namespace std;

//MinHeap
class BinaryHeap {
private:
	int* arr;
	size_t size;
	size_t capacity;
public:
	BinaryHeap() {
		size = 0;
		capacity = 10;
		arr = new int[capacity];
	}
	BinaryHeap(const int* arr, const size_t size) { input_from_arr(arr, size); }
	~BinaryHeap() { clear(); }

	void add(const int data) {
		if (size == capacity) resize_up();
		arr[size++] = data;
		sift_up(size - 1);
	}
	int remove() {
		if (!size) throw exception("Двійкова купа порожня!");
		int result = arr[0];
		arr[0] = arr[size-- - 1];
		sift_down(0);
		return result;
	}
	
	void remove(const int data) {
		
	}

	void input_from_arr(const int* arr, const size_t size) {
		clear();
		this->capacity = size * 2;
		this->size = size;
		this->arr = new int[capacity];
		for (size_t i = 0; i < this->size; i++) this->arr[i] = arr[i];
		heapify();
	};
	
	void clear() {
		delete[] arr;
		arr = NULL;
		capacity = size = 0;
	}

	friend ostream& operator <<(ostream& out, const BinaryHeap& heap) {
		out << "[";
		if (heap.size) out << heap.arr[0];
		else return out << "порожня купа]";
		for (size_t i = 1; i < heap.size; i++)
			out << ", " << heap.arr[i];
		return out << "]";
	}
	void print() { if (!size) cout << "[порожня купа]"; else _print(0); }

private:

	int get_parent_index(const int this_index) { return (this_index / 2) - ((this_index % 2) ? 0 : 1); }
	int get_lchild_index(const int index) { return index * 2 + 1; }
	int get_rchild_index(const int index) { return index * 2 + 2; }


	//return parent_index
	int swap_with_parent(const int index) {
		int parent_index = get_parent_index(index);
		if (parent_index == -1) return -1;
		swap(parent_index, index);
		return parent_index;
	}
	void swap(const int index_1, const int index_2) {
		int temp = arr[index_1];
		arr[index_1] = arr[index_2];
		arr[index_2] = temp;
	}

	void sift_up(const int index) {
		int parent_index = get_parent_index(index);
		if (parent_index == -1) return;
		if (arr[parent_index] > arr[index]) sift_up(swap_with_parent(index));
	}
	void sift_down(const int index) {
		int l_child = get_lchild_index(index);
		int r_child = get_rchild_index(index);

		if (l_child >= size) return;
		if (r_child >= size) r_child = l_child;

		int min_child = (arr[r_child] < arr[l_child]) ? r_child : l_child;

		if (arr[index] > arr[min_child]) {
			swap(index, min_child);
			sift_down(min_child);
		}
	}
	void heapify() {
		for (int i = get_parent_index(size - 1); i >= 0; i--) sift_down(i);
	}


	void _print(const int index, const size_t level = 0) {
		if (index >= size) { cout << ""; return; }
		for (size_t i = 0; i < level; i++) cout << "    ";
		cout << arr[index] << "\n";
		_print(get_lchild_index(index), level + 1);
		_print(get_rchild_index(index), level + 1);
	}

	void resize_up(const double factor = 2.0) {
		if (factor <= 1) return;
		capacity *= factor;
		int* new_arr = new int[++capacity];
		for (size_t i = 0; i < size; i++) new_arr[i] = arr[i];
		delete[] arr;
		arr = new_arr;
	}
};