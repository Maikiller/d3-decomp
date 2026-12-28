typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
int sub_140d6fdc0(int x) {
    if (x >= 0) return (x + 0x8000) & 0xffff0000;
    return -((0x8000 - x) & 0xffff0000);
}
