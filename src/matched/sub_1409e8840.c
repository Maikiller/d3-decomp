typedef unsigned long long u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
void sub_1409e8840(u8 *s) {
  int i;
  *(int*)(s+0x6c) = 0;
  *(int*)(s+0x74) = 0;
  *(int*)(s+0x78) = 0;
  *(u32*)(s+0x288) = 0xffffffffL;
  for (i = 0; i < 256; i++) (s+0x80)[i] = 0;
  (*(int*)(s+0x294))++;
}
