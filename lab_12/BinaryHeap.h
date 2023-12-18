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
	BinaryHeap();
	BinaryHeap(const int* arr, const size_t size) { input_from_arr(arr, size); }
	~BinaryHeap() { clear(); }

	void add(const int data);
	int remove();
	bool remove(const int data);

	void input_from_arr(const int* arr, const size_t size);
	
	void clear();

	friend ostream& operator <<(ostream& out, const BinaryHeap& heap);
	void print() const;

private:
	/*size_t calc_levels() const {
		size_t i = 0;
		size_t count = 0;
		while (i < this->size) { i += pow(2, count); count++; }
		return count;
	}*/
	int get_parent_index(const int this_index) const { return (this_index / 2) - ((this_index % 2) ? 0 : 1); }
	int get_lchild_index(const int index) const { return index * 2 + 1; }
	int get_rchild_index(const int index) const { return index * 2 + 2; }
	int get_index(const int data) const;

	//return parent_index
	int swap_with_parent(const int index);
	void swap(const int index_1, const int index_2);

	void sift_up(const int index);
	void sift_down(const int index);
	void heapify();


	void _print(const int index, const size_t level = 0) const;

	void resize_up(const double factor = 2.0);
};