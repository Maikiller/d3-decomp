#pragma code_seg(".x")
struct R { void *p; __forceinline R() {} __forceinline R(void *q) : p(q) {} ~R(); R(R &&o) throw(); };
#pragma code_seg()
int sub_1409f5c40(int);
R sub_1409f3bf0(int *, void *);
R sub_1409f1dd0(int *, void *);
R sub_1409f1930(int *a, void *b)
{
    switch (sub_1409f5c40(*a)) {
    case 1: return sub_1409f1dd0(a, b);
    case 2: return sub_1409f3bf0(a, b);
    default: return R((void *)0);
    }
}
