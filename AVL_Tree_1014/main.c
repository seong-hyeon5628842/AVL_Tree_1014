#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DATA_SIZE 1000
#define RANGE 10000

/* AVL 트리 노드 구조체 */
typedef struct AVLNode {
    int key;
    struct AVLNode* left;
    struct AVLNode* right;
    int height;
} AVLNode;

/* BST 노드 구조체 */
typedef struct BSTNode {
    int key;
    struct BSTNode* left;
    struct BSTNode* right;
} BSTNode;

/* ==================== 중복 체크 함수 ==================== */
int isDuplicate(int arr[], int size, int value) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == value)
            return 1;
    }
    return 0;
}

/* ==================== 배열 관련 함수 ==================== */
int searchArray(int arr[], int size, int key, int* count) {
    for (int i = 0; i < size; i++) {
        (*count)++;
        if (arr[i] == key)
            return 1;
    }
    return 0;
}

/* ==================== BST 관련 함수 ==================== */
BSTNode* createBSTNode(int key) {
    BSTNode* node = (BSTNode*)malloc(sizeof(BSTNode));
    if (node == NULL) { 
        perror("BST 노드 메모리 할당 실패");
        exit(EXIT_FAILURE);
    }
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

BSTNode* insertBST(BSTNode* root, int key) {
    if (root == NULL) //루트노드가 없을때는 새 노드 생성 함수 호출
        return createBSTNode(key);

	if (key < root->key) //삽입할 키가 현재 노드의 키보다 작으면 왼쪽 서브트리로 이동
        root->left = insertBST(root->left, key);
	else if (key > root->key)// 삽입할 키가 현재 노드의 키보다 크면 오른쪽 서브트리로 이동
        root->right = insertBST(root->right, key);

    return root;
}

int searchBST(BSTNode* root, int key, int* count) {
   // 노드가 없으면 0 을 반환
    if (root == NULL)
        return 0;

    (*count)++;// 탐색 횟수 증가
	// 키가 현재 노드의 키와 같으면 1 반환

    if (key == root->key)
        return 1;
    else if (key < root->key)
        return searchBST(root->left, key, count);
    else
        return searchBST(root->right, key, count);
}

void freeBST(BSTNode* root) {
    if (root != NULL) {
        freeBST(root->left);
        freeBST(root->right);
        free(root);
    }
}

/* ==================== AVL 트리 관련 함수 ==================== */
int getHeight(AVLNode* node) {
    if (node == NULL)
        return 0;
    return node->height;
}

int max_int(int a, int b) {
    return (a > b) ? a : b;
}

int getBalance(AVLNode* node) {
    if (node == NULL)
        return 0;
    return getHeight(node->left) - getHeight(node->right);
}

AVLNode* createAVLNode(int key) {
    AVLNode* node = (AVLNode*)malloc(sizeof(AVLNode));
    if (node == NULL) {
        perror("AVL 노드 메모리 할당 실패");
		exit(EXIT_FAILURE);
    }
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
}

AVLNode* rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

AVLNode* rotateLeft(AVLNode* y) {
    AVLNode* x = y->right;
    AVLNode* T2 = x->left;

    x->left = y;
    y->right = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

AVLNode* insertAVL(AVLNode* node, int key) {
    if (node == NULL)
        return createAVLNode(key);

    if (key < node->key)
        node->left = insertAVL(node->left, key);
    else if (key > node->key)
        node->right = insertAVL(node->right, key);
    else
        return node;

    node->height = 1 + max_int(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    if (balance > 1 && key < node->left->key)
        return rotateRight(node);

    if (balance < -1 && key > node->right->key)
        return rotateLeft(node);

    if (balance > 1 && key > node->left->key) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && key < node->right->key) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

int searchAVL(AVLNode* root, int key, int* count) {
    if (root == NULL)
        return 0;

    (*count)++;

    if (key == root->key)
        return 1;
    else if (key < root->key)
        return searchAVL(root->left, key, count);
    else
        return searchAVL(root->right, key, count);
}

void freeAVL(AVLNode* root) {
    if (root != NULL) {
        freeAVL(root->left);
        freeAVL(root->right);
        free(root);
    }
}

/* ==================== 메인 함수 ==================== */
int main() {
    int data[DATA_SIZE];
    int searchKeys[DATA_SIZE];
    int arr[DATA_SIZE];
    BSTNode* bstRoot = NULL;
    AVLNode* avlRoot = NULL;

    srand(time(NULL));

    /* 1. 중복 없는 0~10000 사이의 정수 1000개 생성 */
    //printf("=== 중복 없는 데이터 생성 중... ===\n");
    int count = 0;
    while (count < DATA_SIZE) {
        int value = rand() % (RANGE + 1);
        if (!isDuplicate(data, count, value)) {
            data[count] = value;
            count++;
        }
    }
    //printf("완료!\n\n");

    /* 2. 각 자료구조에 삽입 */
    //printf("=== 자료구조에 데이터 삽입 중... ===\n");
    for (int i = 0; i < DATA_SIZE; i++) {
        arr[i] = data[i];
        bstRoot = insertBST(bstRoot, data[i]);
        avlRoot = insertAVL(avlRoot, data[i]);
    }
    //printf("완료!\n\n");

    /* 3. 중복 없는 탐색 키 1000개 생성 */
    //printf("=== 탐색 키 생성 중... ===\n");
    count = 0;
    while (count < DATA_SIZE) {
        int value = rand() % (RANGE + 1);
        if (!isDuplicate(searchKeys, count, value)) {
            searchKeys[count] = value;
            count++;
        }
    }
    //printf("완료!\n\n");
    /* 생성된 탐색 키 출력 (처음 20개만) */
    printf("=== 랜덤 수 생성 탐색 키 ===\n");
    printf("랜덤값: ");
    for (int i = 0; i < 20 && i < DATA_SIZE; i++) {
        printf("%d ", searchKeys[i]);
    }
    printf("...\n\n");
    /* 4. 각 자료구조에서 탐색 수행 */
    int arrayCount = 0;
    int bstCount = 0;
    int avlCount = 0;

    printf("=== 탐색 진행 중... ===\n");

    for (int i = 0; i < DATA_SIZE; i++) {
        int tempCount = 0;
        searchArray(arr, DATA_SIZE, searchKeys[i], &tempCount);
        arrayCount += tempCount;
    }

    for (int i = 0; i < DATA_SIZE; i++) {
        int tempCount = 0;
        searchBST(bstRoot, searchKeys[i], &tempCount);
        bstCount += tempCount;
    }

    for (int i = 0; i < DATA_SIZE; i++) {
        int tempCount = 0;
        searchAVL(avlRoot, searchKeys[i], &tempCount);
        avlCount += tempCount;
    }

    printf("완료!\n\n");

    /* 5. 결과 출력 */
    printf("=== 탐색 결과 ===\n");
    printf("Array: 평균 %.2f회 탐색\n", (double)arrayCount / DATA_SIZE);
    printf("BST: 평균 %.2f회 탐색\n", (double)bstCount / DATA_SIZE);
    printf("AVL: 평균 %.2f회 탐색\n", (double)avlCount / DATA_SIZE);

    /* 6. 메모리 해제 */
    freeBST(bstRoot);
    freeAVL(avlRoot);

    return 0;
}