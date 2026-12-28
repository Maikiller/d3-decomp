void sub_1401ec0f0(void *o, unsigned __int64 b, void *c);
void *sub_1401d5f30(void *c, int id);
int sub_1401d5fe0(void *c, int id);
__int64 sub_1401bab30(void *s);
int sub_1406deb80(int a, void *s);
void sub_140412a50(char *o, unsigned __int64 b, void *c)
{
    unsigned v;
    sub_1401ec0f0(o, b, c);
    *(__int64*)(o+0xa08) = sub_1401bab30(sub_1401d5f30(c, 0x64));
    v = sub_1401d5fe0(c, 0x86);
    *(unsigned*)(o+0x9f8) = v > 3 ? 0 : v;
    *(int*)(o+0x9fc) = sub_1401d5fe0(c, 0x55);
    *(int*)(o+0xa00) = sub_1401d5fe0(c, 0xc6);
    *(int*)(o+0xa10) = sub_1406deb80(0x28, sub_1401d5f30(c, 0xb1));
}
