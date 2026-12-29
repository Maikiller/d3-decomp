extern void *g_14167d940;
extern void *sub_1403535f0(void *, int);
extern void sub_140595810(void *, int);
void sub_1403c9d40(int id, int n) {
    if (g_14167d940) {
        void *obj = sub_1403535f0(g_14167d940, id);
        if (obj) sub_140595810(obj, n);
    }
}
