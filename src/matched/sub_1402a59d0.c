typedef void (*Method)(void *, int);
extern char g_14166ee98;
extern char *sub_1402971a0(void *);

void sub_1402a59d0(void) {
    char *obj = sub_1402971a0(&g_14166ee98);
    if (obj[0x18] & 4)
        (*(Method **)obj)[9](obj, 0);
}
