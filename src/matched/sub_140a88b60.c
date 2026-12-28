typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
u64 sub_140a88b60(const char *h, u64 sz, const char *nd, u64 off, u64 cnt){ u64 i, j, r = off <= sz ? off : sz;
 if (cnt == 0) return r; if (sz == 0) return (u64)-1; i = sz - 1; if (r < i) i = r;
 for (;;) { j = 0; while (1) { if (j >= cnt) return i; if (h[i] == nd[j]) break; ++j; } if (i == 0) return (u64)-1; --i; } }
