typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
void sub_14022a360(void *o, int id, void *c);
int sub_1401d5fe0(void *c, int a);
void *sub_1401d5f30(void *c, int a);
struct X { int m(int a); };
static __forceinline __declspec(code_seg(".text$zz")) int W(int a, void *p) { return ((struct X *)p)->m(a); }
void sub_140518c50(char *o, int id, void *c)
{
    if (id != -1) {
        sub_14022a360(o, id, c);
        *(int *)(o + 0xb58) = sub_1401d5fe0(c, 0x111);
        *(int *)(o + 0xb5c) = sub_1401d5fe0(c, 0x112);
        *(int *)(o + 0xb60) = sub_1401d5fe0(c, 0x116);
        *(int *)(o + 0xb64) = W(2, sub_1401d5f30(c, 0x117));
        *(int *)(o + 0xb68) = sub_1401d5fe0(c, 0x119);
        *(int *)(o + 0xb6c) = sub_1401d5fe0(c, 0x118);
    }
}
