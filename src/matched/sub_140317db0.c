extern int *g_14166efd8;
char *sub_140197c90(void);
void sub_140317db0(void) {
    if (g_14166efd8) {
        char *p = sub_140197c90();
        *g_14166efd8 = (unsigned)*(int *)(p + 0xa70) <= 2;
    }
}
