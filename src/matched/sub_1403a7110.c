extern int g_14167c400[];
char *sub_1403a6ad0(int);
void sub_1403a6de0(void *);
void sub_1403a7110(int i) {
    int *slot = &g_14167c400[i];
    if (!*slot) {
        *slot = 1;
        sub_1403a6de0(*(void **)(sub_1403a6ad0(i) + 0x10));
    }
}
