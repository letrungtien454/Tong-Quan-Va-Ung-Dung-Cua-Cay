#include <iostream>
using namespace std;

#define T 2   // 2-3-4 tree

struct BNode {
    int key[3];          // t?i da 3 key
    BNode* child[4];     // t?i da 4 con
    int n;               // s? key hi?n có
    bool leaf;
};

BNode* createNode(bool leaf) {
    BNode* node = new BNode();
    node->leaf = leaf;
    node->n = 0;
    for(int i = 0; i < 4; i++)
        node->child[i] = NULL;
    return node;
}

// ===== DUY?T INORDER =====
void traverse(BNode* root) {
    if(root == NULL) return;

    int i;
    for(i = 0; i < root->n; i++) {
        if(!root->leaf)
            traverse(root->child[i]);
        cout << root->key[i] << " ";
    }
    if(!root->leaf)
        traverse(root->child[i]);
}

// ===== IN SO Ð? THEO LEVEL =====
void printTree(BNode* root, int level = 0) {
    if(root == NULL) return;

    cout << "Level " << level << " : ";
    for(int i = 0; i < root->n; i++)
        cout << root->key[i] << " ";
    cout << endl;

    if(!root->leaf) {
        for(int i = 0; i <= root->n; i++)
            printTree(root->child[i], level + 1);
    }
}

// ===== SPLIT NODE =====
void splitChild(BNode* parent, int i) {
    BNode* full = parent->child[i];
    BNode* newNode = createNode(full->leaf);

    newNode->n = 1;
    newNode->key[0] = full->key[2];

    if(!full->leaf) {
        newNode->child[0] = full->child[2];
        newNode->child[1] = full->child[3];
    }

    full->n = 1;

    for(int j = parent->n; j >= i+1; j--)
        parent->child[j+1] = parent->child[j];

    parent->child[i+1] = newNode;

    for(int j = parent->n-1; j >= i; j--)
        parent->key[j+1] = parent->key[j];

    parent->key[i] = full->key[1];
    parent->n++;
}

// ===== INSERT NON FULL =====
void insertNonFull(BNode* node, int k) {
    int i = node->n - 1;

    if(node->leaf) {
        while(i >= 0 && k < node->key[i]) {
            node->key[i+1] = node->key[i];
            i--;
        }
        node->key[i+1] = k;
        node->n++;
    } else {
        while(i >= 0 && k < node->key[i])
            i--;

        i++;

        if(node->child[i]->n == 3) {
            splitChild(node, i);

            if(k > node->key[i])
                i++;
        }

        insertNonFull(node->child[i], k);
    }
}

// ===== INSERT =====
void insert(BNode*& root, int k) {
    if(root == NULL) {
        root = createNode(true);
        root->key[0] = k;
        root->n = 1;
        return;
    }

    if(root->n == 3) {
        BNode* newRoot = createNode(false);
        newRoot->child[0] = root;

        splitChild(newRoot, 0);

        int i = 0;
        if(k > newRoot->key[0])
            i++;

        insertNonFull(newRoot->child[i], k);
        root = newRoot;
    } else {
        insertNonFull(root, k);
    }
}

// ===== MAIN =====
int main() {
    BNode* root = NULL;

    int arr[] = {10,20,5,6,12,30,7,17};
    int n = sizeof(arr)/sizeof(arr[0]);

    for(int i = 0; i < n; i++)
        insert(root, arr[i]);

    cout << "===== DUYET INORDER =====\n";
    traverse(root);

    cout << "\n\n===== SO DO CAY B =====\n";
    printTree(root);

    return 0;
}
