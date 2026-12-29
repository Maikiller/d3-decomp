struct Result { char *item;
    void *state[3]; };
void sub_1403e3d70(char *, struct Result *, void *);

int sub_14066f950(char *p, void *key) {
    struct Result r;
    sub_1403e3d70(p + 0x3e8, &r, key);
    if (!r.item) return 0;
    return *(int *)(r.item + 0x10);
}
