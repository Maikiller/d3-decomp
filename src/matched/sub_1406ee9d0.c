int sub_1406ecc40(void);
extern int g_141707b10;
extern char * **(*g_140fc18f0)(int);
int sub_1406ee9d0(void) {
    if (sub_1406ecc40()) {
        char * obj = **g_140fc18f0(g_141707b10);
        int *v = *(int **)(obj + 0x1f8);
        if (v) return *v;
    }
    return 0;
}
