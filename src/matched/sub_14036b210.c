extern char *g_1416f5250;
void sub_14036b350(int);

void sub_14036b210(void) {
    char *p = *(char **)(g_1416f5250 + 0xb08);
    if (p) {
        sub_14036b350(0);
        *(int *)(p + 0x1e80) = 0;
    }
}
