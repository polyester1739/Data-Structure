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

typedef enum {
	TYPE_SUM,
	TYPE_MAX,
	TYPE_MIN
} SegmentTreeType;

typedef struct {
	struct SegmentNode* root;
	SegmentTreeType type;
	int defaultValue;
} DynamicSegmentTree;

DynamicSegmentTree* initSegmentTree(int lo, int hi, SegmentTreeType type, int defaultValue);
bool segmentTreeUpdate(DynamicSegmentTree* tree, int index, int value);
bool segmentTreeQuery(DynamicSegmentTree* tree, int queryLow, int queryHigh, int* result);
void deleteSegmentTree(DynamicSegmentTree* tree);

int main(int argc, const char* argv[]) {
	int res;
	bool ok;

	// ========== 测试 1：SUM（默认值 0） ==========
	DynamicSegmentTree* stSum = initSegmentTree(0, 9, TYPE_SUM, 0);
	printf("=== SUM Tree [0,9] default=0 ===\n");

	segmentTreeQuery(stSum, 0, 9, &res);
	printf("Query [0,9]: %d (expected 0)\n", res);

	segmentTreeUpdate(stSum, 2, 5);
	segmentTreeUpdate(stSum, 5, 3);
	segmentTreeUpdate(stSum, 7, 10);

	segmentTreeQuery(stSum, 0, 9, &res);
	printf("After updates, Query [0,9]: %d (expected 18)\n", res);

	segmentTreeQuery(stSum, 2, 5, &res);
	printf("Query [2,5]: %d (expected 8)\n", res);

	segmentTreeQuery(stSum, 0, 1, &res);
	printf("Query [0,1]: %d (expected 0)\n", res);

	segmentTreeQuery(stSum, 6, 9, &res);
	printf("Query [6,9]: %d (expected 10)\n", res);

	// 越界
	ok = segmentTreeUpdate(stSum, -1, 100);
	printf("Update invalid index -1: %s\n", ok ? "true" : "false");
	ok = segmentTreeQuery(stSum, 0, 10, &res);
	printf("Query invalid range [0,10]: %s\n", ok ? "true" : "false");

	deleteSegmentTree(stSum);

	// ========== 测试 2：MAX（默认值 INT_MIN） ==========
	DynamicSegmentTree* stMax = initSegmentTree(0, 5, TYPE_MAX, -1000000000);
	printf("\n=== MAX Tree [0,5] default=-1e9 ===\n");

	segmentTreeQuery(stMax, 0, 5, &res);
	printf("Query [0,5]: %d (expected -1000000000)\n", res);

	segmentTreeUpdate(stMax, 1, 7);
	segmentTreeUpdate(stMax, 3, 12);
	segmentTreeUpdate(stMax, 4, 5);

	segmentTreeQuery(stMax, 0, 5, &res);
	printf("After updates, Query [0,5]: %d (expected 12)\n", res);

	segmentTreeQuery(stMax, 1, 2, &res);
	printf("Query [1,2]: %d (expected 7)\n", res);

	segmentTreeQuery(stMax, 0, 0, &res);
	printf("Query [0,0]: %d (expected -1000000000)\n", res);

	deleteSegmentTree(stMax);

	// ========== 测试 3：MIN（默认值 INT_MAX） ==========
	DynamicSegmentTree* stMin = initSegmentTree(1, 6, TYPE_MIN, 1000000000);
	printf("\n=== MIN Tree [1,6] default=1e9 ===\n");

	segmentTreeQuery(stMin, 1, 6, &res);
	printf("Query [1,6]: %d (expected 1000000000)\n", res);

	segmentTreeUpdate(stMin, 2, 8);
	segmentTreeUpdate(stMin, 4, 3);
	segmentTreeUpdate(stMin, 6, 15);

	segmentTreeQuery(stMin, 1, 6, &res);
	printf("After updates, Query [1,6]: %d (expected 3)\n", res);

	segmentTreeQuery(stMin, 2, 4, &res);
	printf("Query [2,4]: %d (expected 3)\n", res);

	segmentTreeQuery(stMin, 5, 5, &res);
	printf("Query [5,5]: %d (expected 1000000000)\n", res);

	deleteSegmentTree(stMin);

	// ========== 测试 4：空树 ==========
	DynamicSegmentTree* empty = initSegmentTree(5, 3, TYPE_SUM, 0);  // hi < lo
	printf("\n=== Empty Tree ===\n");

	ok = segmentTreeUpdate(empty, 0, 1);
	printf("Update on empty tree: %s\n", ok ? "true" : "false");

	ok = segmentTreeQuery(empty, 0, 0, &res);
	printf("Query on empty tree: %s\n", ok ? "true" : "false");

	deleteSegmentTree(empty);

	// ========== 测试 5：单点区间 ==========
	DynamicSegmentTree* single = initSegmentTree(10, 10, TYPE_SUM, 0);
	printf("\n=== Single Point [10,10] ===\n");

	segmentTreeQuery(single, 10, 10, &res);
	printf("Query [10,10]: %d (expected 0)\n", res);

	segmentTreeUpdate(single, 10, 42);
	segmentTreeQuery(single, 10, 10, &res);
	printf("After update: %d (expected 42)\n", res);

	deleteSegmentTree(single);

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

void initChildrenIfNeeded(DynamicSegmentTree* tree, SegmentNode* cur) {
	if (cur->lo == cur->hi) {
		return;
	}
	else {
		int mid = cur->lo + (cur->hi - cur->lo) / 2;
		if (cur->left == NULL) {
			if (tree->type == TYPE_SUM) {
				int leftSize = mid - cur->lo + 1;
				cur->left = createNode(leftSize * tree->defaultValue, cur->lo, mid);
			}
			else {
				cur->left = createNode(tree->defaultValue, cur->lo, mid);
			}
		}
		if (cur->right == NULL) {
			if (tree->type == TYPE_SUM) {
				int rightSize = cur->hi - mid;
				cur->right = createNode(rightSize * tree->defaultValue, mid + 1, cur->hi);
			}
			else {
				cur->right = createNode(tree->defaultValue, mid + 1, cur->hi);
			}
		}
	}
}

int merge(SegmentTreeType type, int a, int b) {
	switch (type) {
		case TYPE_SUM:
			return a + b;
		case TYPE_MAX:
			return a < b ? b : a;
		case TYPE_MIN:
			return a < b ? a : b;
		default:
			printf("Invalid segment tree type.\n");
			exit(EXIT_FAILURE);
	}
}

DynamicSegmentTree* initSegmentTree(int lo, int hi, SegmentTreeType type, int defaultValue) {
	if (type != TYPE_SUM && type != TYPE_MAX && type != TYPE_MIN) {
		return NULL;
	}

	DynamicSegmentTree* newTree = (DynamicSegmentTree*)malloc(sizeof(DynamicSegmentTree));
	if (!newTree) {
		exit(EXIT_FAILURE);
	}

	newTree->type = type;
	newTree->defaultValue = defaultValue;
	if (hi - lo < 0) {
		newTree->root = NULL;
	}
	else if (type == TYPE_SUM) {
		int size = hi - lo + 1;
		newTree->root = createNode(size * defaultValue, lo, hi);
	}
	else {
		newTree->root = createNode(defaultValue, lo, hi);
	}
	return newTree;
}

void _segmentTreeUpdate(DynamicSegmentTree* tree, SegmentNode* cur, int index, int value) {
	if (cur->lo == cur->hi) {
		cur->mergeValue = value;
		return;
	}
	else {
		initChildrenIfNeeded(tree, cur);
		int mid = cur->lo + (cur->hi - cur->lo) / 2;
		if (index <= mid) {
			_segmentTreeUpdate(tree, cur->left, index, value);
		}
		else {
			_segmentTreeUpdate(tree, cur->right, index, value);
		}
		cur->mergeValue = merge(tree->type, cur->left->mergeValue, cur->right->mergeValue);
	}
}

bool segmentTreeUpdate(DynamicSegmentTree* tree, int index, int value) {
	if (!tree) {
		exit(EXIT_FAILURE);
	}

	if (!tree->root || index < tree->root->lo || index > tree->root->hi) {
		return false;
	}
	else {
		_segmentTreeUpdate(tree, tree->root, index, value);
		return true;
	}
}

int _segmentTreeQuery(DynamicSegmentTree* tree, SegmentNode* cur, int queryLow, int queryHigh) {
	if (cur == NULL) {
		if (tree->type == TYPE_SUM) {
			int querySize = queryHigh - queryLow + 1;
			return querySize * tree->defaultValue;
		}
		else {
			return tree->defaultValue;
		}
	}
	else if (queryLow <= cur->lo && cur->hi <= queryHigh) {
		return cur->mergeValue;
	}
	else {
		int mid = cur->lo + (cur->hi - cur->lo) / 2;
		if (queryHigh <= mid) {
			return _segmentTreeQuery(tree, cur->left, queryLow, queryHigh);
		}
		else if (queryLow > mid) {
			return _segmentTreeQuery(tree, cur->right, queryLow, queryHigh);
		}
		else {
			int leftResult = _segmentTreeQuery(tree, cur->left, queryLow, mid);
			int rightResult = _segmentTreeQuery(tree, cur->right, mid + 1, queryHigh);
			return merge(tree->type, leftResult, rightResult);
		}
	}
}

bool segmentTreeQuery(DynamicSegmentTree* tree, int queryLow, int queryHigh, int* result) {
	if (!tree) {
		exit(EXIT_FAILURE);
	}

	if (!tree->root || queryLow > queryHigh || queryLow < tree->root->lo || queryHigh > tree->root->hi) {
		return false;
	}
	else {
		*result = _segmentTreeQuery(tree, tree->root, queryLow, queryHigh);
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

void deleteSegmentTree(DynamicSegmentTree* tree) {
	if (!tree) {
		exit(EXIT_FAILURE);
	}

	_deleteSegmentTree(tree->root);
	free(tree);
}