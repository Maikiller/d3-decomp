extern char *sub_1401757a0(int, int, int, int);
extern char *g_14146dcc8;
extern int (*sub_140fc1918)(void);
void sub_140176170(void) {
    g_14146dcc8 = sub_1401757a0(0x40, 4, 0, 1);
    *(int *)(g_14146dcc8 + 0x30) = sub_140fc1918();
}
