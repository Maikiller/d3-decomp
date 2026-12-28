typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int x, y; } V;
void sub_140d7d3e0(char *e, u16 point, int dx, int dy, u8 touch)
{
    if (*(u16 *)(e + 0x1ca) != 0) {
        (*(V **)(e + 0xd0))[point].x += dx;
        if (touch)
            (*(u8 **)(e + 0xe0))[point] |= 8;
    }
    if (*(u16 *)(e + 0x1cc) != 0) {
        (*(V **)(e + 0xd0))[point].y += dy;
        if (touch)
            (*(u8 **)(e + 0xe0))[point] |= 0x10;
    }
}
