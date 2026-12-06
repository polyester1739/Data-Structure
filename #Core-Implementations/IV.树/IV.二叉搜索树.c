#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct TreeNode {
	int key;
	int value;
	int size;
	struct TreeNode* left;
	struct TreeNode* right;
} TreeNode;

typedef struct TreeMap {
	TreeNode* root;
} TreeMap;

TreeMap* initTreeMap();
int treeMapGetSize(TreeMap* map);
bool treeMapIsEmpty(TreeMap* map);
void treeMapPut(TreeMap* map, int key, int value);
bool treeMapGet(TreeMap* map, int key, int* result);
void treeMapRemove(TreeMap* map, int key);
bool treeMapContainsKey(TreeMap* map, int key);
int* treeMapGetKeys(TreeMap* map, int* size);
bool treeMapGetFirstKey(TreeMap* map, int* result);
bool treeMapGetLastKey(TreeMap* map, int* result);
bool treeMapGetFloorKey(TreeMap* map, int key, int* result);
bool treeMapGetCeilingKey(TreeMap* map, int key, int* result);
bool treeMapGetKeyAtRank(TreeMap* map, int rank, int* result);
bool treeMapGetRankOfKey(TreeMap* map, int key, int* result);
int treeMapCountGreaterThanKey(TreeMap* map, int key);
int treeMapCountLesserThanKey(TreeMap* map, int key);
int treeMapCountRangeKeys(TreeMap* map, int lo, int hi);
int* treeMapGetGreaterThanKey(TreeMap* map, int key, int* size);
int* treeMapGetLesserThanKey(TreeMap* map, int key, int* size);
int* treeMapGetRangeKeys(TreeMap* map, int lo, int hi, int* size);
void traverseArray(int* arr, int size);
void deleteArray(int* arr);
void deleteTreeMap(TreeMap* map);

int main(int argc, const char* argv[]) {
	TreeMap* map = initTreeMap();

	// 插入测试数据
	int keys[] = { 50, 30, 70, 10, 40, 60, 80, 20, 90 };
	int n = sizeof(keys) / sizeof(keys[0]);
	for (int i = 0; i < n; i++) {
		treeMapPut(map, keys[i], keys[i] * 10);
	}

	printf("Size: %d\n", treeMapGetSize(map));

	// 基本查询
	int val;
	if (treeMapGet(map, 40, &val)) printf("Get 40 -> %d\n", val);
	else printf("Key 40 not found\n");

	// First / Last
	int first, last;
	if (treeMapGetFirstKey(map, &first)) printf("First: %d\n", first);
	if (treeMapGetLastKey(map, &last)) printf("Last: %d\n", last);

	// Floor / Ceiling
	int floorKey, ceilKey;
	if (treeMapGetFloorKey(map, 25, &floorKey)) printf("Floor of 25: %d\n", floorKey);
	if (treeMapGetCeilingKey(map, 25, &ceilKey)) printf("Ceiling of 25: %d\n", ceilKey);

	// Rank 相关（1-based）
	int rankKey, rank;
	if (treeMapGetKeyAtRank(map, 3, &rankKey)) printf("Key at rank 3: %d\n", rankKey);
	if (treeMapGetRankOfKey(map, 60, &rank)) printf("Rank of key 60: %d\n", rank);

	// Count Greater / Lesser
	printf("Count > 45: %d\n", treeMapCountGreaterThanKey(map, 45));
	printf("Count < 45: %d\n", treeMapCountLesserThanKey(map, 45));
	printf("Count in [35, 75]: %d\n", treeMapCountRangeKeys(map, 35, 75));

	// 收集 keys
	int size;
	int* greater = treeMapGetGreaterThanKey(map, 55, &size);
	printf("Keys > 55 (%d):\t", size);
	traverseArray(greater, size);
	deleteArray(greater);

	int* lesser = treeMapGetLesserThanKey(map, 55, &size);
	printf("Keys < 55 (%d):\t", size);
	traverseArray(lesser, size);
	deleteArray(lesser);

	int* range = treeMapGetRangeKeys(map, 35, 75, &size);
	printf("Keys in [35, 75] (%d):\t", size);
	traverseArray(range, size);
	deleteArray(range);

	// 删除测试
	treeMapRemove(map, 50);
	printf("After remove 50, size: %d\n", treeMapGetSize(map));

	int* allKeys = treeMapGetKeys(map, &size);
	printf("All remaining keys:\t");
	traverseArray(allKeys, size);
	deleteArray(allKeys);

	deleteTreeMap(map);
	return 0;
}

TreeNode* createNode(int key, int val) {
	TreeNode* newnode = (TreeNode*)malloc(sizeof(TreeNode));
	if (!newnode) exit(EXIT_FAILURE);
	newnode->key = key;
	newnode->value = val;
	newnode->size = 1;
	newnode->left = NULL;
	newnode->right = NULL;
	return newnode;
}

TreeMap* initTreeMap() {
	TreeMap* map = (TreeMap*)malloc(sizeof(TreeMap));
	if (!map) exit(EXIT_FAILURE);
	map->root = NULL;
	return map;
}

int treeMapGetSize(TreeMap* map) {
	if (!map) exit(EXIT_FAILURE);
	return map->root ? map->root->size : 0;
}

bool treeMapIsEmpty(TreeMap* map) {
	if (!map) exit(EXIT_FAILURE);
	return treeMapGetSize(map) == 0;
}

TreeNode* _treeMapPut(TreeNode* root, int key, int value) {
	if (root == NULL) return createNode(key, value);
	else {
		if (root->key == key) root->value = value;
		else if (root->key > key) root->left = _treeMapPut(root->left, key, value);
		else root->right = _treeMapPut(root->right, key, value);
	
		root->size = 1 + (root->left ? root->left->size : 0) + (root->right ? root->right->size : 0);
		return root;
	}
}

void treeMapPut(TreeMap* map, int key, int value) {
	if (!map) exit(EXIT_FAILURE);
	map->root = _treeMapPut(map->root, key, value);
}

void _treeMapGet(TreeNode* root, int key, int* result, bool* found) {
	if (root == NULL) return;
	else {
		if (root->key == key) {
			*result = root->value;
			*found = true;
		}
		else if (root->key > key) _treeMapGet(root->left, key, result, found);
		else _treeMapGet(root->right, key, result, found);
	}
}

bool treeMapGet(TreeMap* map, int key, int* result) {
	if (!map) exit(EXIT_FAILURE);
	bool found = false;
	_treeMapGet(map->root, key, result, &found);
	return found;
}

TreeNode* getMaxNode(TreeNode* root) {
	if (root == NULL) return NULL;
	while (root->right != NULL) root = root->right;
	return root;
}

TreeNode* getMinNode(TreeNode* root) {
	if (root == NULL) return NULL;
	while (root->left != NULL) root = root->left;
	return root;
}

TreeNode* removeMaxNode(TreeNode* root) {
	if (root == NULL) return NULL;
	if (root->right == NULL) {
		TreeNode* left = root->left;
		free(root);
		return left;
	}
	root->right = removeMaxNode(root->right);

	root->size = 1 + (root->left ? root->left->size : 0) + (root->right ? root->right->size : 0);
	return root;
}

TreeNode* removeMinNode(TreeNode* root) {
	if (root == NULL) return NULL;
	if (root->left == NULL) {
		TreeNode* right = root->right;
		free(root);
		return right;
	}
	root->left = removeMinNode(root->left);

	root->size = 1 + (root->left ? root->left->size : 0) + (root->right ? root->right->size : 0);
	return root;
}

TreeNode* _treeMapRemove(TreeNode* root, int key) {
	if (root == NULL) return NULL;
	else {
		if (root->key == key) {
			if (root->left == NULL) {
				TreeNode* right = root->right;
				free(root);
				return right;
			}
			if (root->right == NULL) {
				TreeNode* left = root->left;
				free(root);
				return left;
			}

			TreeNode* leftMax = getMaxNode(root->left);
			root->key = leftMax->key;
			root->value = leftMax->value;
			root->left = removeMaxNode(root->left);
		}
		else if (root->key > key) root->left = _treeMapRemove(root->left, key);
		else root->right = _treeMapRemove(root->right, key);

		root->size = 1 + (root->left ? root->left->size : 0) + (root->right ? root->right->size : 0);
		return root;
	}
}

void treeMapRemove(TreeMap* map, int key) {
	if (!map) exit(EXIT_FAILURE);
	map->root = _treeMapRemove(map->root, key);
}

bool treeMapContainsKey(TreeMap* map, int key) {
	int dummy;
	return treeMapGet(map, key, &dummy);
}

void _treeMapGetKeys(TreeNode* root, int* ret, int* p) {
	if (root == NULL) return;
	else {
		_treeMapGetKeys(root->left, ret, p);
		ret[(*p)++] = root->key;
		_treeMapGetKeys(root->right, ret, p);
	}
}

int* treeMapGetKeys(TreeMap* map, int* size) {
	*size = treeMapGetSize(map);
	if (*size == 0) return NULL;
	else {
		int* ret = (int*)malloc(sizeof(int) * (*size));
		int p = 0;
		_treeMapGetKeys(map->root, ret, &p);
		return ret;
	}
}

bool treeMapGetFirstKey(TreeMap* map, int* result) {
	if (!map) exit(EXIT_FAILURE);

	TreeNode* minNode = getMinNode(map->root);
	if (!minNode) return false;
	else {
		*result = minNode->key;
		return true;
	}
}

bool treeMapGetLastKey(TreeMap* map, int* result) {
	if (!map) exit(EXIT_FAILURE);

	TreeNode* maxNode = getMaxNode(map->root);
	if (!maxNode) return false;
	else {
		*result = maxNode->key;
		return true;
	}
}

TreeNode* _treeMapGetFloorKey(TreeNode* root, int key) {
	if (root == NULL) return NULL;
	else {
		if (root->key == key) return root;
		else if (root->key > key) return _treeMapGetFloorKey(root->left, key);
		else {
			TreeNode* temp = _treeMapGetFloorKey(root->right, key);
			if (!temp) return root;
			else return temp;
		}
	}
}

bool treeMapGetFloorKey(TreeMap* map, int key, int* result) {
	if (!map) exit(EXIT_FAILURE);

	TreeNode* temp = _treeMapGetFloorKey(map->root, key);
	if (!temp) return false;
	else {
		*result = temp->key;
		return true;
	}
}

TreeNode* _treeMapGetCeilingKey(TreeNode* root, int key) {
	if (root == NULL) return NULL;
	else {
		if (root->key == key) return root;
		else if (root->key > key) {
			TreeNode* temp = _treeMapGetCeilingKey(root->left, key);
			if (!temp) return root;
			else return temp;
		}
		else return _treeMapGetCeilingKey(root->right, key);
	}
}

bool treeMapGetCeilingKey(TreeMap* map, int key, int* result) {
	if (!map) exit(EXIT_FAILURE);

	TreeNode* temp = _treeMapGetCeilingKey(map->root, key);
	if (!temp) return false;
	else {
		*result = temp->key;
		return true;
	}
}

/* 1-based ranking */

TreeNode* _treeMapGetKeyAtRank(TreeNode* root, int rank) {
	if (root == NULL || rank > root->size || rank <= 0) return NULL;
	else {
		int leftSize = (root->left != NULL) ? root->left->size : 0;
		if (rank <= leftSize) return _treeMapGetKeyAtRank(root->left, rank);
		else if (rank == leftSize + 1) return root;
		else return _treeMapGetKeyAtRank(root->right, rank - leftSize - 1);
	}
}

bool treeMapGetKeyAtRank(TreeMap* map, int rank, int* result) {
	if (!map) exit(EXIT_FAILURE);

	TreeNode* temp = _treeMapGetKeyAtRank(map->root, rank);
	if (!temp) return false;
	else {
		*result = temp->key;
		return true;
	}
}

TreeNode* _treeMapGetRankOfKey(TreeNode* root, int key, int* rank) {
	if (root == NULL) return NULL;
	else {
		int leftSize = (root->left != NULL) ? root->left->size : 0;
		if (root->key == key) {
			*rank += leftSize + 1;
			return root;
		}
		else if (root->key < key) {
			*rank += leftSize + 1;
			return _treeMapGetRankOfKey(root->right, key, rank);
		}
		else return _treeMapGetRankOfKey(root->left, key, rank);
	}
}

bool treeMapGetRankOfKey(TreeMap* map, int key, int* result) {
	if (!map) exit(EXIT_FAILURE);

	int rank = 0;
	TreeNode* temp = _treeMapGetRankOfKey(map->root, key, &rank);
	if (!temp) return false;
	else {
		*result = rank;
		return true;
	}
}

void _treeMapCountGreaterThanKey(TreeNode* root, int key, int* count) {
	if (root == NULL) return;
	else {
		if (root->key <= key) _treeMapCountGreaterThanKey(root->right, key, count);
		else {
			int rightSize = (root->right != NULL) ? root->right->size : 0;
			*count += rightSize + 1;
			_treeMapCountGreaterThanKey(root->left, key, count);
		}
	}
}

int treeMapCountGreaterThanKey(TreeMap* map, int key) {
	if (!map) exit(EXIT_FAILURE);

	int count = 0;
	_treeMapCountGreaterThanKey(map->root, key, &count);
	return count;
}

void _treeMapCountLesserThanKey(TreeNode* root, int key, int* count) {
	if (root == NULL) return;
	else {
		if (root->key >= key) _treeMapCountLesserThanKey(root->left, key, count);
		else {
			int leftSize = (root->left != NULL) ? root->left->size : 0;
			*count += leftSize + 1;
			_treeMapCountLesserThanKey(root->right, key, count);
		}
	}
}

int treeMapCountLesserThanKey(TreeMap* map, int key) {
	if (!map) exit(EXIT_FAILURE);

	int count = 0;
	_treeMapCountLesserThanKey(map->root, key, &count);
	return count;
}

int treeMapCountRangeKeys(TreeMap* map, int lo, int hi) {
	if (lo > hi) return 0;
	else {
		int treeSize = treeMapGetSize(map);
		int lesserThanLow = treeMapCountLesserThanKey(map, lo);
		int greaterThanHigh = treeMapCountGreaterThanKey(map, hi);
		return treeSize - lesserThanLow - greaterThanHigh;
	}
}

void _treeMapGetGreaterThanKey(TreeNode* root, int key, int* ret, int* p) {
	if (root == NULL) return;
	else {
		if (root->key <= key) _treeMapGetGreaterThanKey(root->right, key, ret, p);
		else {
			_treeMapGetGreaterThanKey(root->left, key, ret, p);
			ret[(*p)++] = root->key;
			_treeMapGetGreaterThanKey(root->right, key, ret, p);
		}
	}
}

int* treeMapGetGreaterThanKey(TreeMap* map, int key, int* size) {
	*size = treeMapCountGreaterThanKey(map, key);
	if (*size == 0) return NULL;
	else {
		int* ret = (int*)malloc(sizeof(int) * (*size));
		int p = 0;
		_treeMapGetGreaterThanKey(map->root, key, ret, &p);
		return ret;
	}
}

void _treeMapGetLesserThanKey(TreeNode* root, int key, int* ret, int* p) {
	if (root == NULL) return;
	else {
		if (root->key >= key) _treeMapGetLesserThanKey(root->left, key, ret, p);
		else {
			_treeMapGetLesserThanKey(root->left, key, ret, p);
			ret[(*p)++] = root->key;
			_treeMapGetLesserThanKey(root->right, key, ret, p);
		}
	}
}

int* treeMapGetLesserThanKey(TreeMap* map, int key, int* size) {
	*size = treeMapCountLesserThanKey(map, key);
	if (*size == 0) return NULL;
	else {
		int* ret = (int*)malloc(sizeof(int) * (*size));
		int p = 0;
		_treeMapGetLesserThanKey(map->root, key, ret, &p);
		return ret;
	}
}

void _treeMapGetRangeKeys(TreeNode* root, int lo, int hi, int* ret, int* p) {
	if (root == NULL) return;
	else {
		if (root->key < lo) _treeMapGetRangeKeys(root->right, lo, hi, ret, p);
		else if (root->key > hi) _treeMapGetRangeKeys(root->left, lo, hi, ret, p);
		else {
			_treeMapGetRangeKeys(root->left, lo, hi, ret, p);
			ret[(*p)++] = root->key;
			_treeMapGetRangeKeys(root->right, lo, hi, ret, p);
		}
	}
}

int* treeMapGetRangeKeys(TreeMap* map, int lo, int hi, int* size) {
	*size = treeMapCountRangeKeys(map, lo, hi);
	if (*size == 0) return NULL;
	else {
		int* ret = (int*)malloc(sizeof(int) * (*size));
		int p = 0;
		_treeMapGetRangeKeys(map->root, lo, hi, ret, &p);
		return ret;
	}
}

void traverseArray(int* arr, int size) {
	for (int i = 0; i < size; i++) {
		printf("%d\t", arr[i]);
	}
	printf("\n");
}

void deleteArray(int* arr) {
	free(arr);
}

void _deleteTreeMap(TreeNode* root) {
	if (root == NULL) return;
	else {
		_deleteTreeMap(root->left);
		_deleteTreeMap(root->right);
		free(root);
	}
}

void deleteTreeMap(TreeMap* map) {
	_deleteTreeMap(map->root);
	free(map);
}