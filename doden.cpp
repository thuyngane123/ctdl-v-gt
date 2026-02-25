#include <stdio.h>

enum Color { RED, BLACK };

struct RBNode
{
    int Key;
    Color color;
    RBNode* pLeft;
    RBNode* pRight;
    RBNode* pParent;
};

/* ===== T?O NODE ===== */

RBNode* CreateNode(int data)
{
    RBNode* p = new RBNode;
    if (p == NULL) return NULL;

    p->Key = data;
    p->color = RED;
    p->pLeft = p->pRight = p->pParent = NULL;
    return p;
}

/* ===== XOAY TRÁI ===== */

void LeftRotate(RBNode* &root, RBNode* x)
{
    RBNode* y = x->pRight;
    x->pRight = y->pLeft;

    if (y->pLeft != NULL)
        y->pLeft->pParent = x;

    y->pParent = x->pParent;

    if (x->pParent == NULL)
        root = y;
    else if (x == x->pParent->pLeft)
        x->pParent->pLeft = y;
    else
        x->pParent->pRight = y;

    y->pLeft = x;
    x->pParent = y;
}

/* ===== XOAY PH?I ===== */

void RightRotate(RBNode* &root, RBNode* y)
{
    RBNode* x = y->pLeft;
    y->pLeft = x->pRight;

    if (x->pRight != NULL)
        x->pRight->pParent = y;

    x->pParent = y->pParent;

    if (y->pParent == NULL)
        root = x;
    else if (y == y->pParent->pLeft)
        y->pParent->pLeft = x;
    else
        y->pParent->pRight = x;

    x->pRight = y;
    y->pParent = x;
}

/* ===== CÂN B?NG SAU KHI CHÈN ===== */

void FixInsert(RBNode* &root, RBNode* z)
{
    while (z->pParent != NULL && z->pParent->color == RED)
    {
        if (z->pParent == z->pParent->pParent->pLeft)
        {
            RBNode* y = z->pParent->pParent->pRight;

            if (y != NULL && y->color == RED)
            {
                z->pParent->color = BLACK;
                y->color = BLACK;
                z->pParent->pParent->color = RED;
                z = z->pParent->pParent;
            }
            else
            {
                if (z == z->pParent->pRight)
                {
                    z = z->pParent;
                    LeftRotate(root, z);
                }
                z->pParent->color = BLACK;
                z->pParent->pParent->color = RED;
                RightRotate(root, z->pParent->pParent);
            }
        }
        else
        {
            RBNode* y = z->pParent->pParent->pLeft;

            if (y != NULL && y->color == RED)
            {
                z->pParent->color = BLACK;
                y->color = BLACK;
                z->pParent->pParent->color = RED;
                z = z->pParent->pParent;
            }
            else
            {
                if (z == z->pParent->pLeft)
                {
                    z = z->pParent;
                    RightRotate(root, z);
                }
                z->pParent->color = BLACK;
                z->pParent->pParent->color = RED;
                LeftRotate(root, z->pParent->pParent);
            }
        }
    }
    root->color = BLACK;
}

/* ===== CHÈN NODE ===== */

void InsertNode(RBNode* &root, int key)
{
    RBNode* z = CreateNode(key);
    RBNode* y = NULL;
    RBNode* x = root;

    while (x != NULL)
    {
        y = x;
        if (z->Key < x->Key)
            x = x->pLeft;
        else
            x = x->pRight;
    }

    z->pParent = y;

    if (y == NULL)
        root = z;
    else if (z->Key < y->Key)
        y->pLeft = z;
    else
        y->pRight = z;

    FixInsert(root, z);
}

/* ===== DUY?T CÂY ===== */

void Traverse(RBNode* t)
{
    if (t != NULL)
    {
        Traverse(t->pLeft);
        printf("Key: %d, Mau: %s\n", t->Key,
               (t->color == RED ? "Do" : "Den"));
        Traverse(t->pRight);
    }
}

/* ===== XÓA TOÀN B? ===== */

void RemoveAll(RBNode* &t)
{
    if (t != NULL)
    {
        RemoveAll(t->pLeft);
        RemoveAll(t->pRight);
        delete t;
        t = NULL;
    }
}

/* ===== MAIN ===== */

int main()
{
    RBNode* tree = NULL;
    int data;

    do
    {
        printf("Nhap du lieu (-1 de dung): ");
        scanf("%d", &data);
        if (data == -1) break;
        InsertNode(tree, data);
    } while (1);

    printf("\nCay Do-Den vua tao:\n");
    Traverse(tree);

    RemoveAll(tree);
    return 0;
}
