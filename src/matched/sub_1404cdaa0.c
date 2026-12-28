__declspec(dllimport) void *TlsGetValue(unsigned long);
extern unsigned long g_141707b10;
char *sub_1401c4cc0(int);
void *sub_1401c47b0(void*, int);
int sub_14071be60(void);
int sub_14073a810(void*);
void sub_1401c3950(void);
void sub_140362be0(int);
static __forceinline void *Get(int id)
{
    void **c;
    if (id == -1) return 0;
    c = *(void***)(*(char**)*(char***)TlsGetValue(g_141707b10) + 0x198);
    if (!c) return 0;
    return sub_1401c47b0(*c, id);
}
void sub_1404cdaa0(int a)
{
    char *p = sub_1401c4cc0(a);
    if (p) {
        void *o = Get(*(int*)(p + 4));
        if (p[0x12c] & 1) {
            if (!sub_14071be60() && (!o || !sub_14073a810(o)))
                sub_1401c3950();
        }
    }
    sub_140362be0(a);
}
