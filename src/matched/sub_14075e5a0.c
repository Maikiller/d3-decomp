#define I32(p,o) (*(int*)((char*)(p)+(o)))
#define U32(p,o) (*(unsigned*)((char*)(p)+(o)))
int sub_14075e5a0(int v, char *a)
{
    if (v == I32(a,0x11c) || v == I32(a,0x120) || v == I32(a,0x124))
        return 1;
    return v == I32(a,0x128);
}
