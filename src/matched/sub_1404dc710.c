typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
void sub_1404dc710(u64 *first, u64 *last)
{
    u64 *i;
    for (i = first + 1; i != last; ++i) {
        u64 v = *i;
        u64 *h = i;
        while (h != first && v < h[-1]) {
            *h = h[-1];
            --h;
        }
        *h = v;
    }
}
