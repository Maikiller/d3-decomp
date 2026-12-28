typedef int (*VF)(void *);
extern void G(void *);
#pragma code_seg(".x")
static __declspec(noinline) int H(int a)
{
    int r = 1;
    switch (a) { case 0: r = 2; break; case 1: r = 3; break; case 2: r = 4; break; case 3: r = 5; break; case 4: r = 6; break; case 6: r = 7; break; case 8: r = 8; break; }
    return r;
}
#pragma code_seg()
void sub_140392aa0(char *self, int t)
{
    int i = (*(VF **)self)[102](self);
    
    int f;
    self += (__int64)i * 0x30a0;
    G(self + 0x2e0);
    if (t == 8 && *(int *)(self + 0x7a4) == 0) f = 0;
    else f = 1;
    *(int *)(self + 0x7a8) = H(t);
    *(int *)(self + 0x7a0) = f;
}
