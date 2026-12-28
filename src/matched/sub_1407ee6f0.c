typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
typedef struct { char p[0x28]; u32 f28; char q[0x24]; u32 f50, f54; } S;
int sub_1407ee6f0(char *p, S *s, u32 lv)
{
    int n;
    if (!lv) return s->f28 == 0;
    n = *(int*)(*(char**)(p+0xd8)+0x1a8);
    if (n <= 0) return 1;
    if ((s->f50 && lv >= s->f50) || (s->f54 && lv < s->f54)) return 0;
    return (s->f28 >> ((lv - 1) % (u32)n)) & 1;
}
