extern char g_1413e14b0[];
void sub_1401a3f00(char *, char *, int);

void sub_1401a04c0(char *p)
{
    sub_1401a3f00(p, g_1413e14b0, 0x11);
    *(float *)(p + 0x14) = 1.0f;
    *(int *)(p + 0x44) = 0;
}
