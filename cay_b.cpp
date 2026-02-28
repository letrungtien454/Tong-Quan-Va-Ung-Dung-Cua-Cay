#include <iostream>
using namespace std;

#define T 3   // min degree (d?i s? này là thành B-Tree khác)

struct BNode {
    int key[2*T - 1];     // t?i da 2T-1 key
    BNode* child[2*T];    // t?i da 2T con
    int n;                // s? key hi?n có
    bool leaf;
};

BNode* createNode(bool leaf) {
    BNode* node = new BNode();
    node->leaf = leaf;
    node->n = 0;
    for(int i = 0; i < 2*T; i++)
        node->child[i] = NULL;
    return node;
}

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

void splitChild(BNode* parent, int i) {
    BNode* full = parent->child[i];
    BNode* newNode = createNode(full->leaf);

    newNode->n = T - 1;

    for(int j = 0; j < T-1; j++)
        newNode->key[j] = full->key[j + T];

    if(!full->leaf) {
        for(int j = 0; j < T; j++)
            newNode->child[j] = full->child[j + T];
    }

    full->n = T - 1;

    for(int j = parent->n; j >= i+1; j--)
        parent->child[j+1] = parent->child[j];

    parent->child[i+1] = newNode;

    for(int j = parent->n-1; j >= i; j--)
        parent->key[j+1] = parent->key[j];

    parent->key[i] = full->key[T-1];
    parent->n++;
}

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

        if(node->child[i]->n == 2*T - 1) {
            splitChild(node, i);

            if(k > node->key[i])
                i++;
        }

        insertNonFull(node->child[i], k);
    }
}

void insert(BNode*& root, int k) {
    if(root == NULL) {
        root = createNode(true);
        root->key[0] = k;
        root->n = 1;
        return;
    }

    if(root->n == 2*T - 1) {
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

int main() {
    BNode* root = NULL;

    int arr[] = {10,20,5,6,12,30,7,17,40,50,60,70};
    int n = sizeof(arr)/sizeof(arr[0]);

    for(int i = 0; i < n; i++)
        insert(root, arr[i]);

    cout << "===== B-TREE (T = " << T << ") =====\n";
    printTree(root);

    return 0;
}
