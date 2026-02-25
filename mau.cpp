#include <stdio.h>

struct AVLNODE
{
    int Key;
    int bal;  // trang thai can bang
    AVLNODE* pLeft;
    AVLNODE* pRight;
};

AVLNODE* CreateNode(int Data)  // tao node ms
{
    AVLNODE* pNode = new AVLNODE;
    if (pNode == NULL) return NULL;

    pNode->Key = Data;
    pNode->pLeft = NULL;
    pNode->pRight = NULL;
    pNode->bal = 0;
    return pNode;
}

void LeftRotate(AVLNODE* &P)  // xoay trai
{
    AVLNODE *Q = P->pRight;
    P->pRight = Q->pLeft;
    Q->pLeft = P;
    P = Q;
}

void RightRotate(AVLNODE* &P)  // xoay phai
{
    AVLNODE *Q = P->pLeft;
    P->pLeft = Q->pRight;
    Q->pRight = P;
    P = Q;
}

void LeftBalance(AVLNODE* &P)  // lech trai
{
    switch(P->pLeft->bal)
    {
        case 1: // lech trai trai
            RightRotate(P); // xoay phai
            P->bal = 0;
            P->pRight->bal = 0;
            break;

        case 2:
            LeftRotate(P->pLeft); // lech trai phai
            RightRotate(P);

            switch(P->bal)
            {
                case 0:
                    P->pLeft->bal=0;
                    P->pRight->bal=0;
                    break;
                case 1:
                    P->pLeft->bal=0;
                    P->pRight->bal=2;
                    break;
                case 2:
                    P->pLeft->bal=1;
                    P->pRight->bal=0;
                    break;
            }
            P->bal = 0;
    }
}

void RightBalance(AVLNODE* &P)  // lech phai
{
    switch(P->pRight->bal)
    {
        case 1:
            RightRotate(P->pRight); // lech phai trai
            LeftRotate(P);
            P->bal = 0;
            break;

        case 2:
            LeftRotate(P);  // lech phai phai
            P->bal = 0;
            P->pLeft->bal = 0;
            break;
    }
}

int InsertNode(AVLNODE* &tree, int x)
{
    int res;

    if(tree == NULL)  // tao node
    {
        tree = CreateNode(x);
        if(tree == NULL) return -1;
        return 2;
    }

    if(tree->Key == x) return 0; // ko dc trung khoa

    if(x < tree->Key)
    {
        res = InsertNode(tree->pLeft, x); // chen vao 
        if(res < 2) return res;

        switch(tree->bal)// ktra trang thai can bang sau khi chen
        {
            case 0: tree->bal = 1; return 2;
            case 1: LeftBalance(tree); return 1;
            case 2: tree->bal = 0; return 1;
        }
    }
    else
    {
        res = InsertNode(tree->pRight, x);
        if(res < 2) return res;

        switch(tree->bal)
        {
            case 0: tree->bal = 2; return 2;
            case 1: tree->bal = 0; return 1;
            case 2: RightBalance(tree); return 1;
        }
    }
}

void Traverse(AVLNODE* t)  //duyet cay
{
    if(t!=NULL)
    {
        Traverse(t->pLeft);
        printf("Khoa: %d, can bang: %d\n", t->Key,t->bal);
        Traverse(t->pRight);
    }
}

void RemoveAll(AVLNODE* &t)
{
    if(t!=NULL)
    {
        RemoveAll(t->pLeft);
        RemoveAll(t->pRight);
        delete t;
        t = NULL;
    }
}

int main()
{
    AVLNODE *tree = NULL; // khoi tao
    int Data;

    do
    {
        printf("Nhap vao du lieu, -1 de ket thuc: ");
        scanf("%d", &Data);
        if (Data == -1) break;
        InsertNode(tree, Data);
    } while (Data != -1);

    printf("\nCay AVL vua tao:\n");
    Traverse(tree);
    RemoveAll(tree);
    return 0;
}
