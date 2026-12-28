extern char *sub_140116000(void *);
int sub_1404a1170(void *);
unsigned char sub_1406e9e10(void *);
typedef int (*FN)(void *, int);
unsigned char sub_1405754e0(char *a)
{
    char *b = sub_140116000(a);
    if (sub_1404a1170(a)) {
        FN f = (*(FN **)b)[0x98 / 8];
        if (f(b, 0))
            return 0;
        {
            char *c = *(char **)(b + 0x9e0);
            if (c && !sub_1406e9e10(c + 0x30))
                return 0;
        }
    }
    return *(int *)(a + 0x164) == 0;
}
