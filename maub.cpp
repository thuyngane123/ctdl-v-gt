#include <stdio.h>


struct BNode
{
    int n;                  // so khoa hien tai
    int key[MAX];           // mang khoa
    BNode* child[CHILD];    // mang con
    bool leaf;              // la node la?
};

BNode* CreateNode(bool leaf)  // tao node
{
    BNode* p = new BNode;
    p->leaf = leaf;
    p->n = 0;
    for(int i=0;i<CHILD;i++)
        p->child[i] = NULL;
    return p;
}

void Traverse(BNode* root)  // duyet cay
{
    if(root==NULL) return;

    int i;
    for(i=0;i<root->n;i++)
    {
        if(!root->leaf)
            Traverse(root->child[i]);
        printf("%d ", root->key[i]);
    }
    if(!root->leaf)
        Traverse(root->child[i]);
}

void SplitChild(BNode* x, int i, BNode* y)
{
    BNode* z = CreateNode(y->leaf);
    z->n = T-1; // tap node ms ben phai

    for(int j=0;j<T-1;j++)
        z->key[j] = y->key[j+T];

    if(!y->leaf)
        for(int j=0;j<T;j++)
            z->child[j] = y->child[j+T];

    y->n = T-1;

    for(int j=x->n;j>=i+1;j--)
        x->child[j+1] = x->child[j];

    x->child[i+1] = z;

    for(int j=x->n-1;j>=i;j--)
        x->key[j+1] = x->key[j];

    x->key[i] = y->key[T-1];
    x->n++;
}

void InsertNonFull(BNode* x, int k)
{
    int i = x->n - 1;

    if(x->leaf)
    {
        while(i>=0 && k < x->key[i])
        {
            x->key[i+1] = x->key[i];
            i--;
        }
        x->key[i+1] = k;
        x->n++;
    }
    else
    {
        while(i>=0 && k < x->key[i])
            i--;
        i++;

        if(x->child[i]->n == MAX)
        {
            SplitChild(x, i, x->child[i]);
            if(k > x->key[i]) i++;
        }
        InsertNonFull(x->child[i], k);
    }
}

void Insert(BNode* &root, int k)
{
    if(root == NULL)
    {
        root = CreateNode(true);
        root->key[0] = k;
        root->n = 1;
        return;
    }

    if(root->n == MAX)
    {
        BNode* s = CreateNode(false);
        s->child[0] = root;
        SplitChild(s, 0, root);

        int i = 0;
        if(k > s->key[0]) i++;
        InsertNonFull(s->child[i], k);

        root = s;
    }
    else
        InsertNonFull(root, k);
}

void RemoveAll(BNode* &root)
{
    if(root==NULL) return;

    if(!root->leaf)
        for(int i=0;i<=root->n;i++)
            RemoveAll(root->child[i]);

    delete root;
    root = NULL;
}

int main()
{
    BNode* root = NULL;
    int x;

    do
    {
        printf("Nhap vao du lieu, -1 de ket thuc: ");
        scanf("%d", &x);
        if(x == -1) break;
        Insert(root, x);
    } while(x != -1);

    printf("\nCay B vua tao:\n");
    Traverse(root);

    RemoveAll(root);
    return 0;
}
