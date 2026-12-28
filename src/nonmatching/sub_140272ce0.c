extern char g_1416727c0[], g_1414a0b30[], g_14149ec40[];
void sub_140273cb0(int);
void sub_14026c300(void);
int sub_1402729f0(void);
int sub_140701fe0(int);
void sub_14035a170(void*, void*, int, int, int);
char *sub_1401983c0(void*);
void sub_140275e60(int);
void sub_140275ea0(long long);
void sub_140272ce0(void)
{
    sub_140273cb0(1);
    sub_14026c300();
    if (sub_1402729f0())
        sub_14035a170(g_1416727c0, g_1414a0b30, sub_140701fe0(0x6c9), 0, 1);
    {
        char *x = sub_1401983c0(g_14149ec40);
        if (!(x[0x18] & 4)) sub_140275e60(1);
        else if (x[0x18] & 4) sub_140275ea0(1);
    }
}
