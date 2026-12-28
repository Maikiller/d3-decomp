typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
unsigned sub_140115bd0(unsigned char k)
{
 unsigned r = 0;
 switch (k) {
 case 1: r = 0x59504f43; break;
 case 2: r = 0x50445342; break;
 case 4: r = 0x30445342; break;
 case 16: r = 0x474f5043; break;
 case 32: r = 0x50554f43; break;
 }
 return r;
}
