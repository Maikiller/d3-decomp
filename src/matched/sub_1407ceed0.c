extern int g_141707b10;
__declspec(dllimport) void ***sub_140fc18f0(int);
void sub_140174030(void *, void *);
void sub_1407ceed0(void **slot) {
    void ***ctx = sub_140fc18f0(g_141707b10);
    if (*slot) {
        void *owner = **ctx;
        sub_140174030(*(void * *)((char *)owner + 0x1e8), *slot);
        *slot = 0;
    }
}
