typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
int sub_140d72020(u32 x) {
    u32 y;
    while ((y = x & (x - 1)) != 0) x = y;
    return x;
}
