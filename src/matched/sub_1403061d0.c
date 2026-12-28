extern void *g_14166efa0;
extern char g_14159d7c0, g_14159d9d0;
extern void sub_140305a40(void *);
extern void sub_140306380(void *);
extern void sub_140306da0(void *);
extern void sub_140306e30(void);
extern void sub_140305620(void *, void *);
extern void sub_1403066c0(int);

void sub_1403061d0(int type, void **p) {
    if (g_14166efa0) {
        switch (type) {
        case 0:
            sub_140305a40(p);
            sub_140306e30();
            break;
        case 1:
            sub_140306380(*p);
            sub_140306e30();
            break;
        case 2:
            sub_140306da0(p);
            break;
        }
        sub_140305620(&g_14159d9d0, &g_14159d7c0);
        sub_1403066c0( *(int *)((char *)g_14166efa0 + 0x2e8));
    }
}
