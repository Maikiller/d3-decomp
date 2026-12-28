extern void sub_140113190(void *a, void *b);
static int sub_140746160(int id);
extern int sub_140746980(int id);
extern int sub_140746720(void *b);
extern char *sub_140746e20(void *b);
extern int sub_1407f2ae0(void *p);

void sub_140745de0(void *a, char *b)
{
    int id;
    sub_140113190(a, b);
    id = *(int *)(b + 0xc);
    if (id != -1 && sub_140746160(id) && *(int *)(b + 0x14) != 1) {
        __int64 sz = sub_140746980(id);
        int n = sub_140746720(b);
        char *p = sub_140746e20(b);
        int i;
        for (i = 0; i < n; i++) {
            *(int *)(p + 0x100) = sub_1407f2ae0(p);
            p += sz;
        }
    }
}

#pragma code_seg(".text$zz")
__declspec(noinline) static int sub_140746160(int id)
{
    switch (id) {
    case 1: case 2: case 4: case 7: case 9: case 13: case 17: case 22: case 31: case 40: case 51:
        return 1;
    }
    return 0;
}
