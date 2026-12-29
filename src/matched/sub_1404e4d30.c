extern char *g_1416c6410;
extern int sub_1405d7600(char *, void *);
extern void sub_1404e4d90(void);
void sub_1404e4d30(void *arg, void *value) {
    char *p = g_1416c6410;
    *(void * *)(p + 0x88) = value;
    *(int *)(p + 0x78) = 1;
    if (!sub_1405d7600(p, arg)) sub_1404e4d90();
}
