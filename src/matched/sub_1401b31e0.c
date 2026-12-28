typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#pragma code_seg(".aux")
struct Pz { void *v; __forceinline Pz() : v(0) {} __forceinline ~Pz() { v = 0; } };
struct L { char p[0x28]; int x; char q[0x1ec]; Pz a; char r[0x18]; Pz b; char s[0x10]; Pz c; char t[0x10]; };
#pragma code_seg()
void sub_1406fec30(void*, void*, L*);
int sub_1401b31e0(void *a, void *b)
{
    L l;
    sub_1406fec30(a, b, &l);
    return l.x;
}
