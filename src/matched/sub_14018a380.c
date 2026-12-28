typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
void sub_14018a0d0(void*, u64, u64);
void sub_14018a380(void *a, u64 v, u64 n)
{
    if (n) do {
        u64 k = n > 32 ? 32 : n;
        n -= k;
        sub_14018a0d0(a, v >> n, k);
    } while (n);
}
