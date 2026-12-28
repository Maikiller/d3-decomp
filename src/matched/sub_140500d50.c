char *sub_1401d0040(int n);
void sub_140501150(void *a, float f);
void sub_140426cc0(int n);
extern int g_14105b110;
int sub_140500d50(char *a, int *m)
{
    if (*(int *)(a + 0x1078) == 0 && *m == 0x18) {
        char *p = sub_1401d0040(0);
        sub_140501150(a, (float)-(*(int *)(p + 0x32c) / g_14105b110) * *(float *)(a + 0x1094) * 0.01f);
        sub_140426cc0(*(int *)(p + 0x328));
    }
    return 0;
}
