typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
int sub_140d8fc10(int a, u32 n) {
    if (a == 1) return 0;
    if (n < 1240) return 107;
    if (n < 33900) return 1131;
    return 32768;
}
