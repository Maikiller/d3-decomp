extern char g_14104dde0[];
int sub_140170f40(int, int, int);
void sub_140170df0(int, int, int, void*);
void sub_1403bbf90(void*);
void sub_1403bbff0(void*);
void sub_1403b0f50(char *o)
{
    int v = *(int*)(o + 0x16c);
    if (v < 0) {
        if (sub_140170f40(5, 0xf, 0))
            sub_140170df0(5, 0xf, 0, g_14104dde0);
    } else if (*(int*)(o + 0x170) != v) {
        sub_1403bbf90(o);
        *(int*)(o + 0x170) = *(int*)(o + 0x16c);
        sub_1403bbff0(o);
    }
}
