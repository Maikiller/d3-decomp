typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct R { int lo, hi; } R;
R *sub_140aed5f0(char *p, int v){ int i = 0, n = *(int *)(p + 0x68); if (n > 0) { R *r = *(R **)(p + 0x70); do { if (v >= r->lo && v < r->hi) return &(*(R **)(p + 0x70))[i]; i++; r++; } while (i < n); } return 0; }
