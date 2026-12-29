extern void sub_140b9d9a0(void *);
extern char *g_1414124c8;
typedef void (*Release)(void *, void *);
void sub_140b7bc20(void **p) {
    if (p) {
        sub_140b9d9a0(p[0]);
        sub_140b9d9a0(p[1]);
        (*(Release *)(g_1414124c8 + 0x38))(&g_1414124c8, p);
    }
}
