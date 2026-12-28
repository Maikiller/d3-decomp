extern unsigned * sub_14073b920(void *);
extern void sub_140272a10(char *, void *);
extern char * g_1416f5250;

void sub_140272aa0(char *self)
{
    unsigned *p = sub_14073b920(self);
    if (p && p[1] <= 17) {
        char *ctx = *(char **)(g_1416f5250 + 0xb08);
        sub_140272a10(*(char **)(ctx + 0x1e70) + 0x260, self);
    }
}
