#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct SegmentTree {
	int* data;
	int size;
	int (*merger)(int, int);
} SegmentTree;

SegmentTree* initSegmentTree(int* arr, int size, int (*merger)(int, int));
bool segmentTreeUpdate(SegmentTree* tree, int index, int value);
bool segmentTreeQuery(SegmentTree* tree, int queryLow, int queryHigh, int* result);
void deleteSegmentTree(SegmentTree* tree);

int sumMerger(int a, int b) {
	return a + b;
}

int minMerger(int a, int b) {
	return a < b ? a : b;
}

int main(int argc, const char* argv[]) {
	// ========== 测试 1：正常数组（求和） ==========
	int arr[] = { 1, 3, 5, 7, 9, 11 };
	int n = 6;
	SegmentTree* st = initSegmentTree(arr, n, sumMerger);

	int res;
	printf("=== Sum Tree ===\n");

	segmentTreeQuery(st, 0, 5, &res);
	printf("Sum [0,5]: %d (expected 36)\n", res);

	segmentTreeQuery(st, 1, 3, &res);
	printf("Sum [1,3]: %d (expected 15)\n", res);

	segmentTreeQuery(st, 2, 2, &res);
	printf("Sum [2,2]: %d (expected 5)\n", res);

	segmentTreeQuery(st, 0, 2, &res);
	printf("Sum [0,2]: %d (expected 9)\n", res);

	segmentTreeQuery(st, 3, 5, &res);
	printf("Sum [3,5]: %d (expected 27)\n", res);

	// 更新
	segmentTreeUpdate(st, 2, 10);
	segmentTreeQuery(st, 0, 5, &res);
	printf("After update index 2 -> 10, Sum [0,5]: %d (expected 41)\n", res);

	segmentTreeQuery(st, 1, 3, &res);
	printf("After update, Sum [1,3]: %d (expected 20)\n", res);

	// 越界测试
	bool ok = segmentTreeUpdate(st, -1, 100);
	printf("Update invalid index -1: %s\n", ok ? "true" : "false");

	ok = segmentTreeQuery(st, 0, 10, &res);
	printf("Query invalid range [0,10]: %s\n", ok ? "true" : "false");

	deleteSegmentTree(st);

	// ========== 测试 2：最小值 ==========
	SegmentTree* stmin = initSegmentTree(arr, n, minMerger);
	printf("\n=== Min Tree ===\n");

	segmentTreeQuery(stmin, 1, 4, &res);
	printf("Min [1,4]: %d (expected 3)\n", res);

	segmentTreeUpdate(stmin, 3, 0);
	segmentTreeQuery(stmin, 0, 5, &res);
	printf("After update index 3 -> 0, Min [0,5]: %d (expected 0)\n", res);

	deleteSegmentTree(stmin);

	// ========== 测试 3：空树 ==========
	SegmentTree* empty = initSegmentTree(NULL, 0, sumMerger);
	printf("\n=== Empty Tree ===\n");

	ok = segmentTreeUpdate(empty, 0, 1);
	printf("Update on empty tree: %s\n", ok ? "true" : "false");

	ok = segmentTreeQuery(empty, 0, 0, &res);
	printf("Query on empty tree: %s\n", ok ? "true" : "false");

	deleteSegmentTree(empty);

	// ========== 测试 4：单元素 ==========
	int single[] = { 42 };
	SegmentTree* st1 = initSegmentTree(single, 1, sumMerger);
	printf("\n=== Single Element ===\n");

	segmentTreeQuery(st1, 0, 0, &res);
	printf("Query [0,0]: %d (expected 42)\n", res);

	segmentTreeUpdate(st1, 0, 100);
	segmentTreeQuery(st1, 0, 0, &res);
	printf("After update: %d (expected 100)\n", res);

	deleteSegmentTree(st1);

	return 0;
}

void createTree(int* arr, int lo, int hi, int curIndex, SegmentTree* tree) {
	if (lo == hi) {
		tree->data[curIndex] = arr[lo];
	}
	else {
		int mid = lo + (hi - lo) / 2;
		createTree(arr, lo, mid, 2 * curIndex + 1, tree);
		createTree(arr, mid + 1, hi, 2 * curIndex + 2, tree);
		tree->data[curIndex] = tree->merger(tree->data[2 * curIndex + 1], tree->data[2 * curIndex + 2]);
	}
}

SegmentTree* initSegmentTree(int* arr, int size, int (*merger)(int, int)) {
	SegmentTree* newTree = (SegmentTree*)malloc(sizeof(SegmentTree));
	if (!newTree) {
		exit(EXIT_FAILURE);
	}

	newTree->size = size;
	newTree->merger = merger;
	if (size == 0) {
		newTree->data = NULL;
	}
	else {
		newTree->data = (int*)calloc(4 * size, sizeof(int));
		if (!newTree->data) {
			exit(EXIT_FAILURE);
		}
		createTree(arr, 0, size - 1, 0, newTree);
	}
	return newTree;
}

void _segmentTreeUpdate(SegmentTree* tree, int lo, int hi, int curIndex, int index, int value) {
	if (lo == hi) {
		tree->data[curIndex] = value;
		return;
	}
	else {
		int mid = lo + (hi - lo) / 2;
		if (index <= mid) {
			_segmentTreeUpdate(tree, lo, mid, 2 * curIndex + 1, index, value);
		}
		else {
			_segmentTreeUpdate(tree, mid + 1, hi, 2 * curIndex + 2, index, value);
		}
		tree->data[curIndex] = tree->merger(tree->data[2 * curIndex + 1], tree->data[2 * curIndex + 2]);
	}
}

bool segmentTreeUpdate(SegmentTree* tree, int index, int value) {
	if (!tree) {
		exit(EXIT_FAILURE);
	}

	if (!tree->data || index < 0 || index >= tree->size) {
		return false;
	}
	else {
		_segmentTreeUpdate(tree, 0, tree->size - 1, 0, index, value);
		return true;
	}
}

int _segmentTreeQuery(SegmentTree* tree, int lo, int hi, int curIndex, int queryLow, int queryHigh) {
	if (queryLow <= lo && hi <= queryHigh) {
		return tree->data[curIndex];
	}
	else {
		int mid = lo + (hi - lo) / 2;
		if (queryHigh <= mid) {
			return _segmentTreeQuery(tree, lo, mid, 2 * curIndex + 1, queryLow, queryHigh);
		}
		else if (queryLow > mid) {
			return _segmentTreeQuery(tree, mid + 1, hi, 2 * curIndex + 2, queryLow, queryHigh);
		}
		else {
			return tree->merger(
				_segmentTreeQuery(tree, lo, mid, 2 * curIndex + 1, queryLow, queryHigh),
				_segmentTreeQuery(tree, mid + 1, hi, 2 * curIndex + 2, queryLow, queryHigh)
			);
		}
	}
}

bool segmentTreeQuery(SegmentTree* tree, int queryLow, int queryHigh, int* result) {
	if (!tree) {
		exit(EXIT_FAILURE);
	}

	if (!tree->data || queryLow > queryHigh || queryLow < 0 || queryHigh >= tree->size) {
		return false;
	}
	else {
		*result = _segmentTreeQuery(tree, 0, tree->size - 1, 0, queryLow, queryHigh);
		return true;
	}
}

void deleteSegmentTree(SegmentTree* tree) {
	if (!tree) {
		exit(EXIT_FAILURE);
	}

	free(tree->data);
	free(tree);
}