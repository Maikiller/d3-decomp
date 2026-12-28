// sub_140bfa380 (35 bytes) EXACT flags: /O2 /TP /GS- /Zc:inline
typedef unsigned u32; typedef unsigned long long u64; typedef unsigned char u8; typedef long long i64; typedef unsigned short u16;
#pragma pack(push,1)
struct H { char p[5]; u32 n; };
#pragma pack(pop)
struct S { char p[0x38]; H *h; u32 *ids; };
void f(S *s, u32 i){ if(i != s->h->n - 1) s->ids[i] = s->ids[s->h->n - 1]; s->h->n--; }
