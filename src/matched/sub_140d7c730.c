typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
typedef struct { char p[0x18]; int err; int lo; int hi; char p1[0x1e4]; u8 *d; int pos; char p3[4]; u8 op; } S;
void sub_140d7c730(S *s, u32 *out){
  u16 n = (u16)(s->op - 0xaf); u16 i;
  if ((u32)n >= (u32)(s->hi - s->lo + 1)) { s->err = 0x82; return; }
  for (i = 1; i <= n; i++) { int j = i; u8 b = s->d[s->pos + j]; out[j - 1] = b; }
}
