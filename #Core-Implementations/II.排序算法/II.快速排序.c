#include <stdio.h>
#include <stdlib.h>

void quickSortTwoWay(int* array, int size);
void quickSortThreeWay(int* array, int size);

int main(int argc, const char* argv[]) {
	int arr1[] = { 5, 2, 3, 1 };
	int arr1Size = 4;
	int arr2[] = { 5, 1, 1, 2, 0, 0 };
	int arr2Size = 6;

	printf("Before sorting: ");
	for (int i = 0; i < arr1Size; i++) {
		printf("%d\t", arr1[i]);
	}
	printf("\n");

	quickSortTwoWay(arr1, arr1Size);

	printf("After sorting:  ");
	for (int i = 0; i < arr1Size; i++) {
		printf("%d\t", arr1[i]);
	}
	printf("\n");

	printf("Before sorting: ");
	for (int i = 0; i < arr2Size; i++) {
		printf("%d\t", arr2[i]);
	}
	printf("\n");

	quickSortTwoWay(arr2, arr2Size);

	printf("After sorting:  ");
	for (int i = 0; i < arr2Size; i++) {
		printf("%d\t", arr2[i]);
	}
	printf("\n");

	return 0;
}

void swap(int* array, int a, int b) {
	int temp = array[a];
	array[a] = array[b];
	array[b] = temp;
}

void shuffle(int* array, int size) {
	for (int i = 0; i < size; i++) {
		int j = rand() % (size - i) + i;
		swap(array, i, j);
	}
}

int partitionTwoWay(int* array, int lo, int hi) {
	int pivot = array[lo];
	int i = lo + 1, j = hi;

	while (i <= j) {
		while (i <= j && array[i] <= pivot) {
			i++;
		}
		while (i <= j && array[j] > pivot) {
			j--;
		}

		if (i < j) {
			swap(array, i, j);
		}
	}
	
	swap(array, lo, j);
	return j;
}

void _quickSortTwoWay(int* array, int lo, int hi) {
	if (lo >= hi) {
		return;
	}

	int p = partitionTwoWay(array, lo, hi);
	_quickSortTwoWay(array, lo, p - 1);
	_quickSortTwoWay(array, p + 1, hi);
}

void quickSortTwoWay(int* array, int size) {
	shuffle(array, size);
	_quickSortTwoWay(array, 0, size - 1);
}

void partitionThreeWay(int* array, int lo, int hi, int* range) {
	int pivot = array[lo];
	int lt = lo, gt = hi, i = lo;

	while (i <= gt) {
		if (array[i] < pivot) {
			swap(array, lt, i);
			lt++;
			i++;
		}
		else if (array[i] > pivot) {
			swap(array, i, gt);
			gt--;
		}
		else {
			i++;
		}
	}
	range[0] = lt;
	range[1] = gt;
}

void _quickSortThreeWay(int* array, int lo, int hi) {
	if (lo >= hi) {
		return;
	}

	int range[2];
	partitionThreeWay(array, lo, hi, range);
	_quickSortThreeWay(array, lo, range[0] - 1);
	_quickSortThreeWay(array, range[1] + 1, hi);
}

void quickSortThreeWay(int* array, int size) {
	shuffle(array, size);
	_quickSortThreeWay(array, 0, size - 1);
}