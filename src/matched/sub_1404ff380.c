void sub_1401fa720(void *o, unsigned __int64 b, void *c);
int sub_1401d5fe0(void *c, int id);
float sub_1401d6190(void *c, int id);
extern float const k_140fe6838;
void sub_1404ff380(char *o, unsigned __int64 b, void *c)
{
    sub_1401fa720(o, b, c);
    *(unsigned*)(o+0xaa0) = (unsigned)(sub_1401d6190(c, 0xfe) * 60.0f);
    *(unsigned*)(o+0xaa4) = (unsigned)(sub_1401d6190(c, 0xff) * 60.0f);
    *(float*)(o+0xaa8) = sub_1401d6190(c, 0x100);
    *(int*)(o+0xaac) = sub_1401d5fe0(c, 0x101);
    *(int*)(o+0xab0) = sub_1401d5fe0(c, 0x102);
}
