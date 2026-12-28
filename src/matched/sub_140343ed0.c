/* 0x140343ed0 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
int *sub_140343ed0(int *a, int *b, int *c) {
  if (*a < *b) { if (*b < *c) return b; else if (*a < *c) return c; else return a; }
  else if (*a < *c) return a; else if (*b < *c) return c; else return b; }
