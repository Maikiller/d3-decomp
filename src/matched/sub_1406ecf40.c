#define I(p,n) (*(int *)((char *)(p) + (n)))
extern int sub_1406ee550(void), g_141707b10;
extern char ***(*g_140fc18f0)(int);
int sub_1406ecf40(void) {
    if (sub_1406ee550()) return 0x46;
    int n = I(**g_140fc18f0(g_141707b10),0x38);
    return n > 1 ? n : 1;
}
