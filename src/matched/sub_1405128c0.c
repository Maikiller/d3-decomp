typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
void **sub_140197c50(void);
void sub_1401ba4e0(void *b, void *a, void *c);
void **sub_1401ba3b0(void);
void sub_140513e40(void *o, int a, int b);
void sub_1403c8a20(int a, void *g);
extern char g_1413efe20;
static __forceinline __declspec(code_seg(".text$zz")) int IsLow(char *o) { int r = 0; if (*(u32 *)(o + 0xa70) <= 2) r = 1; return r; }
void sub_1405128c0(char *o)
{
    char buf[0x210];
    void **p = sub_140197c50();
    sub_1401ba4e0(buf, p[0], p + 1);
    {
        void **q = sub_1401ba3b0();
        if (*(void **)buf != *q && *(void **)(o + 0x30) != *(void **)buf)
            return;
    }
    sub_140513e40(o, IsLow(o) ? 1 : 4, 1);
    if (*(int *)(o + 0xa6c) != -1)
        sub_1403c8a20(*(int *)(o + 0xa6c), &g_1413efe20);
}
