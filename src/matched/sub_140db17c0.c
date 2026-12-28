typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
void sub_140db17c0(u8 *o, void *buf, u32 n)
{
    *(void **)(o + 0x630) = buf;
    *(u64 *)(o + 0x30) = 0;
    *(u64 *)(o + 0x38) = 0;
    *(u64 *)(o + 0x40) = 0;
    *(u64 *)(o + 0x20) = 0;
    *(u32 *)(o + 0x638) = n;
    *(void **)(o + 0x640) = buf;
    *(u32 *)(o + 0x28) = 1;
}
