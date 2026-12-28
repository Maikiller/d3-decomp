typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
int sub_140d6e020(u32 v) {
    int r = 0;
    if (v >= 0x10000) { v >>= 16; r = 16; }
    if (v >= 0x100) { v >>= 8; r += 8; }
    if (v >= 0x10) { v >>= 4; r += 4; }
    if (v >= 4) { v >>= 2; r += 2; }
    if (v >= 2) r++;
    return r;
}
