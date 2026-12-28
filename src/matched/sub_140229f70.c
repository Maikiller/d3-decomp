typedef struct { __int64 id; char name[0x208]; } Str;
extern __int64 *sub_140197c50(void);
extern __int64 *sub_1401ba3b0(void);
extern void sub_1401ba4e0(void *d, __int64 id, void *name);

void sub_140229f70(char *a)
{
    Str s;
    __int64 *x;
    if (*(unsigned char *)(a + 0xc58) & 1) {
        x = sub_140197c50();
        sub_1401ba4e0(&s, *x, x + 1);
        if (s.id == *sub_1401ba3b0() || *(__int64 *)(a + 0x30) == s.id) {
            if (*(void (**)(void *))(a + 0xcf8))
                (*(void (**)(void *))(a + 0xcf8))(a + 0x30);
            (*(void (***)(void *, int, int, int))a)[0x148 / 8](a, 1, 0, 0);
        }
    }
}
