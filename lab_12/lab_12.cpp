#include <iostream>
#include <Windows.h>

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

	BinaryHeap(const int* arr, const size_t size) {
		this->capacity = size * 2;
		this->size = size;
		this->arr = new int[capacity];
		for (size_t i = 0; i < this->size; i++) this->arr[i] = arr[i];
	}

	~BinaryHeap() { clear(); }

	void clear() {
		delete[] arr;
		arr = NULL;
		size = 0;
	}

	void push(const int data) {
		if (size == capacity) resize_up();
		arr[size++] = data;
		
		int this_index = size-1;
		int parent_index = get_parent_index(this_index);

		while (parent_index > -1 && arr[parent_index] > arr[this_index]) {
			this_index = swap_with_parent(this_index);
			parent_index = get_parent_index(this_index);
		}
	}

	int pop() {
		if (!size) throw exception("Двійкова купа порожня!");
		int result = arr[0];
		arr[0] = arr[size-- - 1];
		_shift_down(0);
		return result;
	}

	void heapify() {
		int last_parent_index = get_parent_index(size - 1);
		for (int i = last_parent_index; i >= 0; i--) _shift_down(i);
	}

	void resize_up(const double factor = 2.0) {
		if (factor <= 1) return;
		capacity *= factor;
		int* new_arr = new int[capacity];
		for (size_t i = 0; i < size; i++) new_arr[i] = arr[i];
		delete[] arr;
		arr = new_arr;
	}

	friend ostream& operator <<(ostream& out, const BinaryHeap& heap) {
		out << "[";
		if (heap.size) out << heap.arr[0];
		else return out << "порожня купа]";
		for (size_t i = 1; i < heap.size; i++)
			out << ", " << heap.arr[i];
		return out << "]";
	}

private:
	//return parent_index
	int swap_with_parent(const int index) {
		int parent_index = get_parent_index(index);
		if (parent_index == -1) return -1;
		int temp = arr[parent_index];
		arr[parent_index] = arr[index];
		arr[index] = temp;
		return parent_index;
	}

	//return parent_index
	int get_parent_index(const int this_index) { return (this_index / 2) - ((this_index % 2) ? 0 : 1); }

	int get_lchild_index(const int index) { return index * 2 + 1; }
	int get_rchild_index(const int index) { return index * 2 + 2; }

	/*void _shift_down(int index) {
		int l_child = get_lchild_index(index);
		int r_child = get_rchild_index(index);
		
		if (l_child >= size) return;
		if (r_child >= size) r_child = l_child;

		int min_child = (arr[r_child] < arr[l_child]) ? r_child : l_child;
		
		while (arr[index] > arr[min_child]) {
			int temp = arr[index];
			arr[index] = arr[min_child];
			arr[min_child] = temp;

			index = min_child;
			l_child = get_lchild_index(index);
			r_child = get_rchild_index(index);
			
			if (l_child >= size) return;
			if (r_child >= size) r_child = l_child;

			min_child = (arr[r_child] < arr[l_child]) ? r_child : l_child;
		}
	}*/

	void _shift_down(int index) {
		int l_child = get_lchild_index(index);
		int r_child = get_rchild_index(index);
		
		if (l_child >= size) return;
		if (r_child >= size) r_child = l_child;
		
		int min_child = (arr[r_child] < arr[l_child]) ? r_child : l_child;
		
		if (arr[index] > arr[min_child]) {
			int temp = arr[index];
			arr[index] = arr[min_child];
			arr[min_child] = temp;
			_shift_down(min_child);
		}
	}

	void _shift_up(int index) {
		int parent_index = get_parent_index(index);
		if (parent_index == -1) return;
		if (arr[parent_index] > arr[index]) _shift_up(swap_with_parent(index));
	}
};

int main()
{
	SetConsoleOutputCP(1251);
	/*
	BinaryHeap minHeap;

	minHeap.push(4);
	minHeap.push(7);
	minHeap.push(24);
	minHeap.push(10);
	minHeap.push(15);
	minHeap.push(25);
	minHeap.push(84);
	minHeap.push(17);
	minHeap.push(71);
	minHeap.push(1);
	
	cout << minHeap << endl;
	*/

	int arr[10] = { 7, 12, 4, 3, 15, 10, 2, 1, 0, 8 };

	BinaryHeap minHeap2(arr, 10);

	cout << minHeap2 << "\n";

	minHeap2.heapify();

	cout << minHeap2 << "\n\n";

	cout << "Pop element = " << minHeap2.pop() << "\n\n";
	
	cout << minHeap2 << "\n\n\n";

	try {
		while (true) cout << "Pop element = " << minHeap2.pop() << "\n\n";
	}
	catch (exception ex) { cout << "Error! " << ex.what() << "\n"; }

	cout << "\n\n" << minHeap2;
}
