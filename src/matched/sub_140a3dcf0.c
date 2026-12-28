typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_140a3dcf0(char *s, int f){ char v = f ? -1 : 0; char *e = s + 0x20; s += 0x10; do { if (*s++ != v) return 0; } while (s < e); return 1; }
