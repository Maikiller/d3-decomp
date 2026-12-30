extern char *g_14166f0a8;
extern char *g_1416f5250;
char *sub_14017dce0(void);
void sub_14010fb00(char *, char *, int);
void sub_140346590(void) {
    char *p = g_14166f0a8;
    sub_14010fb00(p + 0xa3c, sub_14017dce0(), 0x400);
    *(unsigned *)(p + 0xa38) = *(unsigned *)(g_1416f5250 + 0x20);
}
