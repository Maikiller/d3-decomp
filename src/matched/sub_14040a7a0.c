typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
typedef struct N{int id; int f4; u64 key; u8 pad[0x228]; struct N*next;} N;
N*sub_14040a7a0(N**h,int id,int f,u64 key,int any){ if(h){N*nx=*h; while(nx){N*n=nx; nx=n->next; if(n->id==id && n->key==key && (any || n->f4==f)) return n;}} return 0;}
