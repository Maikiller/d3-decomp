typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int top; int x; int neg; u32 *d; } B;
int sub_140a46a70(B *a, u32 w){ if (a->neg != 1) { if (a->top > 1 || a->d[0] > w) return 1; return a->d[0] < w ? -1 : 0; } return -1; }
