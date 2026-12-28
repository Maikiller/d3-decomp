typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
typedef __int64 i64;typedef unsigned __int64 u64;
void sub_1401f7ba0(int a, int b, int c, u64 *v, u64 *o1, u64 *o2)
{
    if (a == b) *o1 = *v;
    if (a == c) *o2 = *v;
}
