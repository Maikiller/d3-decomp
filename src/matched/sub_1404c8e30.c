typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
typedef struct { u8 a[0x54]; int v[11]; } E;
void sub_1404c8e30(u8 **p, u16 i, int *s)
{
    E *e = (E *)*(u8 **)(*p + 0x120) + i;
    int *d = e->v;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
}
