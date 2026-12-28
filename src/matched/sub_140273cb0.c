extern char * sub_140197e50(void);
extern void sub_140275e60(int);
extern int sub_140701fe0(int);
extern void sub_140359b10(char *, int);
extern char g_1416727c0;

void sub_140273cb0(int value)
{
    char *p = sub_140197e50();
    if (p) {
        *(int *)(p + 0x6e8) = value;
        if (!value) {
            sub_140275e60(0);
            sub_140359b10(&g_1416727c0, sub_140701fe0(0x6c9));
        }
    }
}
