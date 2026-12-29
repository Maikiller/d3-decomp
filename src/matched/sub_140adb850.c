struct Key { void *p; int id; };
extern void *g_14180af80;
void *sub_140ad9f10(void *, const struct Key *);
void *sub_140adb850(void *p, int id) {
    if (!g_14180af80) return 0;
    struct Key key;
    key.id = id;
    key.p = p;
    return sub_140ad9f10(g_14180af80, &key);
}
