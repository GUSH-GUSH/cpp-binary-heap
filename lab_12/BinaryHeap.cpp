#include "BinaryHeap.h"

//public

BinaryHeap::BinaryHeap() { size = 0; capacity = 10; arr = new int[capacity]; }

void BinaryHeap::add(const int data) {
	if (size == capacity) resize_up();
	arr[size++] = data;
	sift_up(size - 1);
}

int BinaryHeap::remove() {
	if (!size) throw exception("Двійкова купа порожня!");
	int result = arr[0];
	arr[0] = arr[size-- - 1];
	sift_down(0);
	return result;
}

bool BinaryHeap::remove(const int data) {
	int index = get_index(data);
	if (index == -1) return false;
	arr[index] = arr[size-- - 1];
	sift_down(index);
	return true;
}

void BinaryHeap::input_from_arr(const int* arr, const size_t size) {
	clear();
	this->capacity = size * 2;
	this->size = size;
	this->arr = new int[capacity];
	for (size_t i = 0; i < this->size; i++) this->arr[i] = arr[i];
	heapify();
};

void BinaryHeap::clear() {
	delete[] arr;
	arr = NULL;
	capacity = size = 0;
}

ostream& operator <<(ostream& out, const BinaryHeap& heap) {
	out << "[";
	if (heap.size) out << heap.arr[0];
	else return out << "порожня купа]";
	for (size_t i = 1; i < heap.size; i++)
		out << ", " << heap.arr[i];
	return out << "]";
}

void BinaryHeap::print () const {
	if (!size) cout << "[порожня купа]\n";
	else { cout << "root\nv\n"; _print(0); }
}

//private



int BinaryHeap::get_index(const int data) const {
	for (size_t i = 0; i < size; i++) if (arr[i] == data) return i;
	return -1;
}

//return parent_index
int BinaryHeap::swap_with_parent(const int index) {
	int parent_index = get_parent_index(index);
	if (parent_index == -1) return -1;
	swap(parent_index, index);
	return parent_index;
}

void BinaryHeap::swap(const int index_1, const int index_2) {
	int temp = arr[index_1];
	arr[index_1] = arr[index_2];
	arr[index_2] = temp;
}

void BinaryHeap::sift_up(const int index) {
	int parent_index = get_parent_index(index);
	if (parent_index == -1) return;
	if (arr[parent_index] > arr[index]) sift_up(swap_with_parent(index));
}

void BinaryHeap::sift_down(const int index) {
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

void BinaryHeap::heapify() {
	for (int i = get_parent_index(size - 1); i >= 0; i--)
		sift_down(i);
}


void BinaryHeap::_print(const int index, const size_t level) const {
	if (index >= size) { cout << ""; return; }
	for (size_t i = 0; i < level; i++) cout << "|   ";
	cout << arr[index] << "\n";
	_print(get_rchild_index(index), level + 1);
	_print(get_lchild_index(index), level + 1);
}


void BinaryHeap::resize_up(const double factor) {
	if (factor <= 1) return;
	capacity *= factor;
	int* new_arr = new int[++capacity];
	for (size_t i = 0; i < size; i++) new_arr[i] = arr[i];
	delete[] arr;
	arr = new_arr;
}

/*
void BinaryHeap::_print(const int index, const size_t level) const {
	int p_index = get_parent_index(index);
	int max_index = p_index== -1? 0 : size - (size - pow(2, level));
	bool is_draw = p_index != -1 && p_index <= max_index;
	if (is_draw) {
		for (size_t i = 0; i < level; i++) cout << "|   ";
	}
	if (index >= size) {
		cout << "\n"; return;
	}
	//if (!is_draw) for (size_t i = 0; i < level; i++) cout << "|   ";
	cout << arr[index] << "\n";
	_print(get_rchild_index(index), level + 1);
	_print(get_lchild_index(index), level + 1);
}
*/
/*
void BinaryHeap::_print(const int index, const size_t level) const {
	size_t max_full_level = calc_levels();
	bool is_draw = level < max_full_level;
	if (is_draw) {
		for (size_t i = 0; i < level; i++) cout << "|   ";
	}
	if (index >= size) {
		if(is_draw) cout << "\n"; return;
	}
	//if (!is_draw) for (size_t i = 0; i < level; i++) cout << "|   ";
	cout << arr[index] << "\n";
	_print(get_rchild_index(index), level + 1);
	_print(get_lchild_index(index), level + 1);
}
*/