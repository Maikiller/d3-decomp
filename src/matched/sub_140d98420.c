typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { u32 sig; u32 version; u32 sig2; u32 size; } H4;
u8 sub_140d98420(u32 *h) {
    if (h[0] == 0x50465230 && h[1] <= 4 && h[3] >= 0x3a && h[2] == 0xd0a) return 1;
    return 0;
}
