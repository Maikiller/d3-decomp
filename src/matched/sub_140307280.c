extern void *g_14166efb0;
extern void sub_140175470(void *, int);
extern void *sub_1401ba3b0(void);
extern void sub_1403076d0(void *);

void sub_140307280(void) {
    if (g_14166efb0) {
        sub_140175470(g_14166efb0, 0xc);
        g_14166efb0 = 0;
    }
    sub_1403076d0(sub_1401ba3b0());
}
