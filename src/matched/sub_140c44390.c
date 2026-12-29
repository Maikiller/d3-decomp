extern char g_14118bf58;
extern void sub_140c43350(void *, void *, void *);
extern void (*g_141414840)(void *);
void sub_140c44390(char *p, void *q) {
    void *v = *(void **)(p + 0x10);
    sub_140c43350(q, p, &g_14118bf58);
    g_141414840(v);
}
