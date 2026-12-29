extern "C" unsigned sub_1406e7ea0(void *);
extern "C" bool sub_1406e81e0(void *, void *);
extern "C" void sub_1402dff10(void *, void *);
extern "C" void sub_140648730(void *, void *);
struct Node { Node *next; char key[0x10]; void *value; };
struct Table {
    unsigned mask;
    Node *find(void *key) {
        unsigned m = mask;
        unsigned i = m & sub_1406e7ea0(key);
        for (Node *n = (*(Node ***)((char *)this + 0x10))[i]; n; n = n->next)
            if (sub_1406e81e0((char *)n + 0x8, key))
                return n;
        return 0;
    }
};
extern "C" void sub_1406489f0(char *p, void *key) {
    Table *t = (Table *)(p + 0x60);
    Node *n = t->find(key);
    if (n) {
        void *value = *(void **)((char *)n + 0x18);
        sub_1402dff10(t, key);
        sub_140648730(p + 0x8, value);
    }
}
