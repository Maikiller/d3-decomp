extern int g_141707b10;
__declspec(dllimport) char *sub_140fc18f0(int);
void sub_1401756f0(void *, int);
void sub_1408ccfc0(void) {
    char *p = sub_140fc18f0(g_141707b10);
    if (*(void **)(p + 0x20)) {
        sub_1401756f0(*(void **)(p + 0x20), 0);
        *(void **)(p + 0x20) = 0;
    }
}
