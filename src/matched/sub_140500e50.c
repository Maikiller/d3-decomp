typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
void sub_1401ec0f0(void *o, int b, void *c);
int sub_1401d5fe0(void *c, int a);
float sub_1401d6190(void *c, int a);
void sub_1401d6250(void *c, int a, void *p);
void sub_140500e50(char *o, int b, void *c)
{
    sub_1401ec0f0(o, b, c);
    *(int *)(o + 0x9f8) = sub_1401d5fe0(c, 0x103);
    *(float *)(o + 0x9fc) = sub_1401d6190(c, 0x109);
    *(float *)(o + 0xa00) = sub_1401d6190(c, 0x10a);
    *(float *)(o + 0xa04) = sub_1401d6190(c, 0x10b);
    *(float *)(o + 0xa08) = sub_1401d6190(c, 0x10c);
    sub_1401d6250(c, 0x10d, o + 0xa0c);
    sub_1401d6250(c, 0x10e, o + 0xa14);
}
