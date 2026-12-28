typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct{char p[20];}E; typedef struct{char p[0x120];E**c;char q[0x40];int sh;}S;
E* sub_14052c090(S*s,u16 i){return &s->c[(u64)i>>*(u8*)&s->sh][i&((1u<<s->sh)-1)];}
