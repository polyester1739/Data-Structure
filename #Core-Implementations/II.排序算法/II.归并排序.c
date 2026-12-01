#include <stdio.h>
#include <stdlib.h>

void mergeSort(int* array, int size);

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

	mergeSort(arr1, arr1Size);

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

	mergeSort(arr2, arr2Size);

	printf("After sorting:  ");
	for (int i = 0; i < arr2Size; i++) {
		printf("%d\t", arr2[i]);
	}
	printf("\n");

	return 0;
}

void merge(int* array, int lo, int mid, int hi, int* temp) {
	for (int i = lo; i <= hi; i++) {
		temp[i] = array[i];
	}

	int i = lo, j = mid + 1;
	for (int k = lo; k <= hi; k++) {
		if (i > mid) {
			array[k] = temp[j++];
		}
		else if (j > hi) {
			array[k] = temp[i++];
		}
		else if (temp[i] > temp[j]) {
			array[k] = temp[j++];
		}
		else {
			array[k] = temp[i++];
		}
	}
}

void _mergeSort(int* array, int lo, int hi, int* temp) {
	if (lo >= hi) {
		return;
	}

	int mid = lo + (hi - lo) / 2;
	_mergeSort(array, lo, mid, temp);
	_mergeSort(array, mid + 1, hi, temp);
	merge(array, lo, mid, hi, temp);
}

void mergeSort(int* array, int size) {
	int* temp = (int*)malloc(sizeof(int) * size);
	if (!temp) exit(EXIT_FAILURE);

	_mergeSort(array, 0, size - 1, temp);
	free(temp);
}