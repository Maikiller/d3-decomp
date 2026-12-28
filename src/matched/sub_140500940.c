typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
void sub_140500940(u8 *p, u64 v)
{
    void (*fn)(u8 *, u64) = *(void (**)(u8 *, u64))(p + 0xef8);
    *(u64 *)(p + 0xe90) = v;
    if (fn) fn(p, v);
}
