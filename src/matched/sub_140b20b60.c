typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct E { int a, b, c; } E;
int sub_140b20b60(E **a)
{
    int n;
    for (n = 0; a[n]; n++) if (a[n]->c == -1) break;
    return n;
}
