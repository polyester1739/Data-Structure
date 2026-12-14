#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct SegmentNode {
	int lo;
	int hi;
	int mergeValue;
	struct SegmentNode* left;
	struct SegmentNode* right;
} SegmentNode;

typedef struct {
	struct SegmentNode* root;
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

SegmentNode* createNode(int mergeValue, int lo, int hi) {
	SegmentNode* newnode = (SegmentNode*)malloc(sizeof(SegmentNode));
	if (!newnode) {
		exit(EXIT_FAILURE);
	}
	newnode->lo = lo;
	newnode->hi = hi;
	newnode->mergeValue = mergeValue;
	newnode->left = NULL;
	newnode->right = NULL;
	return newnode;
}

SegmentNode* createTree(int* arr, int lo, int hi, int (*merger)(int, int)) {
	if (lo == hi) {
		return createNode(arr[lo], lo, hi);
	}
	else {
		int mid = lo + (hi - lo) / 2;
		SegmentNode* left = createTree(arr, lo, mid, merger);
		SegmentNode* right = createTree(arr, mid + 1, hi, merger);
		SegmentNode* newnode = createNode(merger(left->mergeValue, right->mergeValue), lo, hi);
		newnode->left = left;
		newnode->right = right;
		return newnode;
	}
}

SegmentTree* initSegmentTree(int* arr, int size, int (*merger)(int, int)) {
	SegmentTree* newTree = (SegmentTree*)malloc(sizeof(SegmentTree));
	if (!newTree) {
		exit(EXIT_FAILURE);
	}

	if (size == 0) {
		newTree->root = NULL;
	}
	else {
		newTree->root = createTree(arr, 0, size - 1, merger);
	}
	newTree->merger = merger;
	return newTree;
}

void _segmentTreeUpdate(SegmentNode* cur, int index, int value, int (*merger)(int, int)) {
	if (cur->lo == cur->hi) {
		cur->mergeValue = value;
		return;
	}
	else {
		int mid = cur->lo + (cur->hi - cur->lo) / 2;
		if (index <= mid) {
			_segmentTreeUpdate(cur->left, index, value, merger);
		}
		else {
			_segmentTreeUpdate(cur->right, index, value, merger);
		}
		cur->mergeValue = merger(cur->left->mergeValue, cur->right->mergeValue);
	}
}

bool segmentTreeUpdate(SegmentTree* tree, int index, int value) {
	if (!tree) {
		exit(EXIT_FAILURE);
	}

	if (!tree->root || index < tree->root->lo || index > tree->root->hi) {
		return false;
	}
	else {
		_segmentTreeUpdate(tree->root, index, value, tree->merger);
		return true;
	}
}

int _segmentTreeQuery(SegmentNode* cur, int queryLow, int queryHigh, int (*merger)(int, int)) {
	if (queryLow <= cur->lo && cur->hi <= queryHigh) {
		return cur->mergeValue;
	}
	else {
		int mid = cur->lo + (cur->hi - cur->lo) / 2;
		if (queryHigh <= mid) {
			return _segmentTreeQuery(cur->left, queryLow, queryHigh, merger);
		}
		else if (queryLow > mid) {
			return _segmentTreeQuery(cur->right, queryLow, queryHigh, merger);
		}
		else {
			return merger(
				_segmentTreeQuery(cur->left, queryLow, mid, merger),
				_segmentTreeQuery(cur->right, mid + 1, queryHigh, merger)
			);
		}
	}
}

bool segmentTreeQuery(SegmentTree* tree, int queryLow, int queryHigh, int* result) {
	if (!tree) {
		exit(EXIT_FAILURE);
	}

	if (!tree->root || queryLow > queryHigh || queryLow < tree->root->lo || queryHigh > tree->root->hi) {
		return false;
	}
	else {
		*result = _segmentTreeQuery(tree->root, queryLow, queryHigh, tree->merger);
		return true;
	}
}

void _deleteSegmentTree(SegmentNode* root) {
	if (root == NULL) {
		return;
	}
	else {
		_deleteSegmentTree(root->left);
		_deleteSegmentTree(root->right);
		free(root);
	}
}

void deleteSegmentTree(SegmentTree* tree) {
	if (!tree) {
		exit(EXIT_FAILURE);
	}

	_deleteSegmentTree(tree->root);
	free(tree);
}