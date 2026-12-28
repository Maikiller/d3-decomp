__declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
extern unsigned long g_141707b10;
extern void *sub_1401757a0(int size, int a, int b, int c);
void *sub_1408a5f80(void)
{
    char *t = (char *)TlsGetValue(g_141707b10);
    void *p = *(void **)(t + 0x88);
    if (!p) {
        p = sub_1401757a0(0x8000, 4, 0, 0);
        *(void **)(t + 0x88) = p;
    }
    return p;
}
