typedef void (*Release)(void *, void *);
extern Release *g_1414124b0;
void sub_140b9ade0(char *p) {
    void **slot = (void **)(p + 8);
    if (*slot) {
        g_1414124b0[7](&g_1414124b0, *slot);
        *slot = 0;
    }
}
