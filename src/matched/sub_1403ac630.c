__declspec(dllimport) void *TlsGetValue(unsigned long);
extern unsigned long g_141707b10;
char *sub_1401c4770(void*, unsigned short);
int sub_1403baa10(int);
int sub_1401c4e40(int);
void *sub_14073ee90(int);
void sub_1401dabe0(void*, int);
int sub_1403ac630(int a, int b)
{
    int r;
    char *o = sub_1401c4770(**(void***)(*(char**)*(char***)TlsGetValue(g_141707b10) + 0x198), (unsigned short)a);
    *(int*)(o + 0x90) = b;
    r = sub_1403baa10(a);
    if (sub_1401c4e40(a))
        sub_1401dabe0(sub_14073ee90(a), r);
    return r;
}
