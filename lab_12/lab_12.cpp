#include <iostream>
#include <string>
#include <Windows.h>

using namespace std;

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
