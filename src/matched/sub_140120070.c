typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
i64 sub_140120070(i64 ns)
{
    i64 s = ns / 1000000000;
    i64 r = s + 946684800;
    if (ns < 0 && ns != s * 1000000000)
        r--;
    return r;
}
