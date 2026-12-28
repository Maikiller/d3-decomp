extern void *g_14166ef50;
extern char g_1415bfc60;
extern char *sub_140197f80(void *);
extern void sub_140514d10(char *, __int64, void *);
typedef void (*Set)(void *, int, int);

void sub_1402d5b70(void) {
    void *obj = g_14166ef50;
    if (obj) {
        (*(Set *)(*(char **)obj + 0x8))(obj, 2, 0);
        char *target = sub_140197f80(&g_1415bfc60);
        sub_140514d10(target, 2, 0);
    }
}
