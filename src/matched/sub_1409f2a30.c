typedef unsigned long long u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u8 f; u64 a, b, c, d; } S;
void sub_1409f2a30(u8 *p, u8 *q) {
  if (*(u64*)(p+0x90) >= *(u64*)(p+0x88)) {
    S s;
    *(u64*)(q+0x20) += *(u64*)(p+0x98);
    s.f = 0; s.a = 0; s.b = 0; s.c = 0; s.d = 0;
    *(S*)(p+0x78) = s;
  }
}
