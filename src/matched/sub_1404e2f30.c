void sub_1407e8a20(void*, int, void*, int, int, int, float, void*, void*, int, float, void*, float);
void sub_1404e2710(void*, float, int);
void sub_1404e2f30(char *t, char *p)
{
    int f = *(int*)(p + 0x34) | 0x20;
    void *q = p + 0x48;
    *(int*)(t + 8) = 1;
    sub_1407e8a20(t, *(int*)(p + 0xc), p + 0x18, f, *(int*)(p + 0x38), *(int*)(p + 0x3c), *(float*)(p + 0x24), p + 0x28, p + 0x10, *(int*)(p + 0x40), *(float*)(p + 0x44), q, *(float*)(p + 0x64));
    sub_1404e2710(t, 0.0f, 2);
}
