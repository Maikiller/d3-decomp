struct Item { char *name; unsigned id; };
extern int sub_14010f4a0(void *, void *);
bool f(Item *a, Item *b) {
    int cmp = sub_14010f4a0(a->name, b->name);
    if (cmp < 0) return true;
    if (cmp > 0) return false;
    return a->id < b->id;
}
