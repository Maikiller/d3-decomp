extern void *g_14167d940;
int sub_1403c7c40(void);
void *sub_1403535f0(void *, int);
void sub_140596220(void *);
void sub_1403c9a80(int id) {
    if (sub_1403c7c40() && g_14167d940) {
        void *item = sub_1403535f0(g_14167d940, id);
        if (item) sub_140596220(item);
    }
}
