typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
#define DIG(c) ((c) >= '0' && (c) <= '9')
const u8 *sub_140a0eed0(const u8 *p, int *mn, int *mx, int *err){ int min = 0, max = -1;
 while (DIG(*p)) { min = min * 10 + *p++ - '0'; if (min > 65535) { *err = 5; return p; } }
 if (*p == '}') max = min; else { if (*(++p) != '}') { max = 0; while (DIG(*p)) { max = max * 10 + *p++ - '0'; if (max > 65535) { *err = 5; return p; } } if (max < min) { *err = 4; return p; } } }
 *mn = min; *mx = max; return p; }
