typedef unsigned long long u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
void sub_1409bea80(void *p) { *(volatile u64*)((u8*)p+0x10) = 0; *(volatile u64*)((u8*)p+0x30) = 1; *(volatile u64*)((u8*)p+0x38) = 0; }
