extern "C" unsigned sub_140175420(int);
extern "C" int sub_14072f430(void *, int);
struct Node { Node *next; int key; int pad; int value; };
static __forceinline Node *find(char *self, int key) {
    Node *n = (*(Node ***)(self + 0x18))[sub_140175420(key) & 0xf];
    while (n) { if (n->key == key) return n; n = n->next; }
    return 0;
}
extern "C" int sub_14072f650(char *self, int key) {
    Node *n = find(self, key);
    if (!n) return sub_14072f430(self, key);
    return n->value;
}
