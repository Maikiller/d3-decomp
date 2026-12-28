extern char *g_141672b08;
char *sub_14017dce0(void *);
int sub_140364800(void) {
    char *p = sub_14017dce0(g_141672b08 + 0x78);
    return p ? *(int *)(p + 0x8) : -1;
}
