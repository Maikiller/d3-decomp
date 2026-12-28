typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u32 c[2]; u32 h[4]; } S;
void sub_140116770(S *s)
{
 s->c[0] = s->c[1] = 0;
 s->h[0] = 0x67452301;
 s->h[1] = 0xefcdab89;
 s->h[2] = 0x98badcfe;
 s->h[3] = 0x10325476;
}
