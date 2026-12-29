extern "C" void sub_140175be0(void *);
struct String {
    char *data;
    __int64 size, capacity;
    ~String() { if (capacity >= 0) sub_140175be0(data); }
};
struct Node {
    void *parent;
    struct Node *left, *right;
    struct Key { String text; __forceinline ~Key() {} } value;
};
typedef struct { Node *root, *first, *last; __int64 size; } Tree;
extern "C" void sub_140a73870(Tree *,Node *);

extern "C" Node *sub_140abcbd0(Tree *,Node *,Tree *);
extern "C" Tree *sub_140ab8b70(Tree *self, Tree *from)
{
    if (self != from) {
        Node *p = self->root;
        while (p) {
            Node *next;
            sub_140a73870(self,p->left);
            next = p->right;
            p->value.~Key();
            sub_140175be0(p);
            p = next;
        }
        self->root = 0;
        self->first = (Node *)self;
        self->last = (Node *)self;
        self->size = 0;
        if (from->root) {
            Node *root = sub_140abcbd0(self,from->root,self);
            self->root = root;
            Node *first = root;
            while (first->left) first = first->left;
            self->first = first;
            while (root->right) root = root->right;
            self->last = root;
            self->size = from->size;
        }
    }
    return self;
}
