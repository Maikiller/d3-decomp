typedef unsigned long long u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u8 pad[0x50]; u8 *zbits; u8 pad2[0x1c]; int numZ; u8 pad3[0x208]; u32 bsBuff; int bsLive; } E;
void sub_1409e9840(E *s, int n, u32 v) {
  while (s->bsLive >= 8) {
    s->zbits[s->numZ] = (u8)(s->bsBuff >> 24);
    s->numZ++;
    s->bsBuff <<= 8;
    s->bsLive -= 8;
  }
  s->bsBuff |= (v << (32 - s->bsLive - n));
  s->bsLive += n;
}
