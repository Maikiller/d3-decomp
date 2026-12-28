typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
char *sub_140a4bcd0(char *f, char *l, char *d){ for (; f != l; ++f, ++d) { char t = *f; *f = *d; *d = t; } return d; }
