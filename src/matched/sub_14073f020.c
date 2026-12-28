extern unsigned long g_tls;
extern __declspec(dllimport) void *TlsGetValue(unsigned long);
char *sub_14073f020(int i) {
    if (i == -1) return 0;
    return *(char **)(**(char ***)TlsGetValue(g_tls) + 0x140) + ((__int64)i * 0xe7f0 + 0x60);
}
