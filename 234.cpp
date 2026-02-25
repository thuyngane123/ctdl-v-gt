#include <stdio.h>

#define MAX_KEYS 3
#define MAX_CHILD 4

struct Node234
{
    int keyCount;
    int key[MAX_KEYS];
    Node234* child[MAX_CHILD];
    bool isLeaf;
};

/* ===== T?O NODE ===== */

Node234* CreateNode(bool leaf)
{
    Node234* p = new Node234;
    p->keyCount = 0;
    p->isLeaf = leaf;
    for(int i = 0; i < MAX_CHILD; i++)
        p->child[i] = NULL;
    return p;
}

/* ===== TÁCH NODE KHI Ð?Y ===== */

void SplitChild(Node234* parent, int i)
{
    Node234* full = parent->child[i];
    Node234* newNode = CreateNode(full->isLeaf);

    newNode->keyCount = 1;
    newNode->key[0] = full->key[2];

    if(!full->isLeaf)
    {
        newNode->child[0] = full->child[2];
        newNode->child[1] = full->child[3];
    }

    full->keyCount = 1;

    for(int j = parent->keyCount; j >= i+1; j--)
        parent->child[j+1] = parent->child[j];

    parent->child[i+1] = newNode;

    for(int j = parent->keyCount-1; j >= i; j--)
        parent->key[j+1] = parent->key[j];

    parent->key[i] = full->key[1];
    parent->keyCount++;
}

/* ===== CHÈN VÀO NODE CHUA Ð?Y ===== */

void InsertNonFull(Node234* node, int k)
{
    int i = node->keyCount - 1;

    if(node->isLeaf)
    {
        while(i >= 0 && k < node->key[i])
        {
            node->key[i+1] = node->key[i];
            i--;
        }
        node->key[i+1] = k;
        node->keyCount++;
    }
    else
    {
        while(i >= 0 && k < node->key[i]) i--;
        i++;

        if(node->child[i]->keyCount == 3)
        {
            SplitChild(node, i);
            if(k > node->key[i]) i++;
        }
        InsertNonFull(node->child[i], k);
    }
}

/* ===== CHÈN NODE ===== */

void Insert(Node234* &root, int k)
{
    if(root == NULL)
    {
        root = CreateNode(true);
        root->key[0] = k;
        root->keyCount = 1;
        return;
    }

    if(root->keyCount == 3)
    {
        Node234* newRoot = CreateNode(false);
        newRoot->child[0] = root;
        SplitChild(newRoot, 0);

        int i = (k > newRoot->key[0]) ? 1 : 0;
        InsertNonFull(newRoot->child[i], k);

        root = newRoot;
    }
    else
        InsertNonFull(root, k);
}

/* ===== DUY?T CÂY ===== */

void Traverse(Node234* node)
{
    if(node == NULL) return;

    for(int i = 0; i < node->keyCount; i++)
    {
        Traverse(node->child[i]);
        printf("%d ", node->key[i]);
    }
    Traverse(node->child[node->keyCount]);
}

/* ===== XÓA TOÀN B? ===== */

void RemoveAll(Node234* &node)
{
    if(node == NULL) return;

    for(int i = 0; i <= node->keyCount; i++)
        RemoveAll(node->child[i]);

    delete node;
    node = NULL;
}

/* ===== MAIN ===== */

int main()
{
    Node234* tree = NULL;
    int data;

    do
    {
        printf("Nhap du lieu (-1 de dung): ");
        scanf("%d", &data);
        if(data == -1) break;
        Insert(tree, data);
    } while(1);

    printf("\nCay 2-3-4:\n");
    Traverse(tree);

    RemoveAll(tree);
    return 0;
}
