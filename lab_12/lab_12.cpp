#include <iostream>
#include <string>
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

	BinaryHeap(const int* arr, const size_t size) { input_from_arr(arr, size); }

	~BinaryHeap() { clear(); }

	void clear() {
		delete[] arr;
		arr = NULL;
		capacity = size = 0;
	}

	void add(const int data) {
		if (size == capacity) resize_up();
		arr[size++] = data;
		_sift_up(size - 1);
	}

	int remove() {
		if (!size) throw exception("Двійкова купа порожня!");
		int result = arr[0];
		arr[0] = arr[size-- - 1];
		_sift_down(0);
		return result;
	}

	void input_from_arr(const int* arr, const size_t size) {
		clear();
		this->capacity = size * 2;
		this->size = size;
		this->arr = new int[capacity];
		for (size_t i = 0; i < this->size; i++) this->arr[i] = arr[i];
		heapify();
	};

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

	void swap(const int index_1, const int index_2) {
		int temp = arr[index_1];
		arr[index_1] = arr[index_2];
		arr[index_2] = temp;
	}

	//return parent_index
	int swap_with_parent(const int index) {
		int parent_index = get_parent_index(index);
		if (parent_index == -1) return -1;
		swap(parent_index, index);
		return parent_index;
	}

	int get_parent_index(const int this_index) { return (this_index / 2) - ((this_index % 2) ? 0 : 1); }

	int get_lchild_index(const int index) { return index * 2 + 1; }
	int get_rchild_index(const int index) { return index * 2 + 2; }

	/*
	void sift_down() {
		for (int i = get_parent_index(size - 1); i >= 0; i--) _sift_down(i);
	}

	void sift_up() { for (int i = 1; i < size; i++) _sift_up(i); }
	*/

	void heapify() {
		for (int i = get_parent_index(size - 1); i >= 0; i--) _sift_down(i);
	}

	void _sift_up(const int index) {
		int parent_index = get_parent_index(index);
		if (parent_index == -1) return;
		if (arr[parent_index] > arr[index]) _sift_up(swap_with_parent(index));
	}

	void _sift_down(const int index) {
		int l_child = get_lchild_index(index);
		int r_child = get_rchild_index(index);
		
		if (l_child >= size) return;
		if (r_child >= size) r_child = l_child;
		
		int min_child = (arr[r_child] < arr[l_child]) ? r_child : l_child;
		
		if (arr[index] > arr[min_child]) {
			swap(index, min_child);
			_sift_down(min_child);
		}
	}

	void resize_up(const double factor = 2.0) {
		if (factor <= 1) return;
		capacity *= factor;
		int* new_arr = new int[++capacity];
		for (size_t i = 0; i < size; i++) new_arr[i] = arr[i];
		delete[] arr;
		arr = new_arr;
	}


	void _print(const int index, const size_t level = 0) {
		if (index >= size) { cout << ""; return; }

		for (size_t i = 0; i < level; i++) cout << "    ";
		cout << arr[index] << "\n";

		_print(get_lchild_index(index), level + 1);
		_print(get_rchild_index(index), level + 1);
	}

};

template <typename T>
T Input(string message = "Введіть значення") {
	T value;
	cout << message << ": "; cin >> value;
	return value;
}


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

	BinaryHeap heap (arr, 10);

	int answ;
	string result;
	do {
		system("cls");
		cout << heap << "\n\n";
		heap.print();

		cout << "\n";

		if (result != "") { cout << "###  Результат: " << result; result = ""; }

		cout << "\n";
		cout << "\n**********************";
		cout << "\n#1 -> Додати";
		cout << "\n#2 -> Видалити елемент";
		cout << "\n#3 -> Видалити мінімум";
		cout << "\n#4 -> Ввести з масиву";
		cout << "\n----------------------";
		cout << "\n#5 -> Очистити";
		cout << "\n**********************";
		cout << "\n\n#0 -> Вихід";

		cout << "\n\nВибір: "; cin >> answ;

		cout << "\n";
		switch (answ) {
		case 1:	//		Додати
			heap.add(Input<int>("Введіть елемент"));
			break;
		/*case 2:	//		Видалити елемент
			try { heap.remove(Input<int>("Введіть елемент")); }
			catch (exception ex) { result = "ERROR!  " + string(ex.what()); }
			break;*/
		case 3:	//		Видалити мінімум
			try { result = to_string(heap.remove()); }
			catch (exception ex) { result = ex.what(); }
			break;
		case 4:{
			int size;
			do { size = Input<int>("Введіть розмір масиву"); } while (size <= 0);
			int* arr = new int[size];
			cout << "\n";
			for (int i = 0; i < size; i++) { cout << "Введіть елемент [" << i << "]: "; cin >> arr[i]; }
			heap.input_from_arr(arr, size);
			delete[] arr;
			break;
		}
		case 5:	//		Очистити
			heap.clear();
			break;
		}
	} while (answ != 0);
}
