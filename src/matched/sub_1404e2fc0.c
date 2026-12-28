void sub_1407e8ae0(void*, int, void*, void*, int, int, float, float, void*, float);
void sub_1404e2710(void*, float, int);
void sub_1404e2fc0(char *t, char *p)
{
    int f = *(int*)(p + 0x28) | 0x20;
    void *q = p + 0x38;
    *(int*)(t + 8) = 1;
    sub_1407e8ae0(t, *(int*)(p + 0xc), p + 0x10, p + 0x1c, f, *(int*)(p + 0x2c), *(float*)(p + 0x30), *(float*)(p + 0x34), q, *(float*)(p + 0x54));
    sub_1404e2710(t, 0.0f, 2);
}
