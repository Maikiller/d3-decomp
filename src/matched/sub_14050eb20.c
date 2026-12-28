void sub_14050ce70(void *o, unsigned __int64 b, void *c);
int sub_1401d5fe0(void *c, int id);
float sub_1401d6190(void *c, int id);
void sub_1401d6250(void *c, int id, void *out);
void sub_14050eb20(char *o, unsigned __int64 b, void *c)
{
    sub_14050ce70(o, b, c);
    *(int*)(o+0xdb0) = sub_1401d5fe0(c, 0x55);
    *(int*)(o+0xdb4) = sub_1401d5fe0(c, 0x56);
    *(float*)(o+0xdb8) = sub_1401d6190(c, 0x53);
    *(float*)(o+0xdbc) = sub_1401d6190(c, 0x54);
    sub_1401d6250(c, 0x5c, o+0xda0);
    sub_1401d6250(c, 0x5b, o+0xda8);
}
