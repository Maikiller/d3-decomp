typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
typedef struct { int x, y; } I;
#pragma code_seg(".aux")
static __inline int eq(const I *a, const I *b)
{
    return a->x == b->x && a->y == b->y;
}
#pragma code_seg()
int sub_1408389d0(I *a, I *b)
{
    if (a->x != -1 && eq(a, b)) return 1;
    return 0;
}
