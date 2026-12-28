__declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
extern unsigned long g_idx;
extern void *sub_1401c47b0(void *a, int id);
void *sub_1401c0370(int id)
{
    if (id != -1) {
        void **o = *(void ***)(**(char ***)TlsGetValue(g_idx) + 0x198);
        if (o) return sub_1401c47b0(*o, id);
    }
    return 0;
}
