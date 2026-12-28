typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
typedef struct { char p[0x14]; u32 v; } E;
typedef struct { char p[88]; } B;
int sub_140770bb0(char *p)
{
    u64 n = *(u32*)(p+0x8c) / sizeof(E);
    int s = 0;
    int i;
    for (i = 0; i < (int)n; i++)
        s += (u32)((*(E**)(p+0x80))[i].v / sizeof(B));
    return s;
}
