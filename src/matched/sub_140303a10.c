extern void *g_14166efa0;
extern char g_14159b8d0, g_14159bae0;
extern void sub_140302c80(void *);
extern void sub_140304220(void *);
extern void sub_1403051a0(void *);
extern void sub_140305340(void);
extern void sub_140305620(void *, void *);
extern void sub_1403044d0(int);

void sub_140303a10(int type, void **p) {
    if (g_14166efa0) {
        switch (type) {
        case 0:
            sub_140302c80(p);
            sub_140305340();
            break;
        case 1:
            sub_140304220(*p);
            sub_140305340();
            break;
        case 2:
            sub_1403051a0(p);
            break;
        }
        sub_140305620(&g_14159bae0, &g_14159b8d0);
        sub_1403044d0( *(int *)((char *)g_14166efa0 + 0x1a0));
    }
}
