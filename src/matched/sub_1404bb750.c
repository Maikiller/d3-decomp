int sub_1401d5fe0(void *c, int id);
float sub_1401d6190(void *c, int id);
void sub_1401fa720(void *o, int b, void *c);
void sub_1404bb750(char *o, int b, void *c)
{
    if (b == -1) return;
    if (sub_1401d5fe0(c, 0xc8)) *(int*)(o+0xaa0) = -1;
    *(float*)(o+0xaa4) = sub_1401d6190(c, 0xc9);
    *(float*)(o+0xaa8) = sub_1401d6190(c, 0xca) * 0.017453292f;
    *(float*)(o+0xaac) = sub_1401d6190(c, 0xcb);
    sub_1401fa720(o, b, c);
}
