extern void **sub_1401983c0(void *);
extern char g_1415fc7d0;
extern int g_1413eff00;
extern int g_1413efef8[2];

void sub_1403e9d60(void) {
    void **v = sub_1401983c0(&g_1415fc7d0);
    ((void (*)(void *, int))(*(void ***)v)[9])(v, 0);
    g_1413eff00 = -1;
    g_1413efef8[0] = 0;
    g_1413efef8[1] = 0;
}
