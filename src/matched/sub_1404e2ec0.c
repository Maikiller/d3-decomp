void sub_1407e8930(void*, void*, void*, int, int, void*, float, float);
void sub_1404e2710(void*, float, int);
void sub_1404e2ec0(char *t, char *p)
{
    int f = *(int*)(p + 0x24) | 0x20;
    *(int*)(t + 8) = 1;
    sub_1407e8930(t, p + 0xc, p + 0x18, f, *(int*)(p + 0x28), p + 0x2c, *(float*)(p + 0x44), *(float*)(p + 0x48));
    sub_1404e2710(t, 0.0f, 2);
}
