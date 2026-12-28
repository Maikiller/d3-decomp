typedef unsigned long long u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
void sub_1409bad30(void *p) { *(volatile u64*)((u8*)p+0x10) = 0; *(volatile u64*)((u8*)p+0x18) = 0; *(volatile u64*)((u8*)p+0x20) = 0; *(volatile u8*)((u8*)p+0x28) = 1; *(volatile u32*)((u8*)p+0x2c) = 0; *(volatile u64*)((u8*)p+0x30) = 0; }
