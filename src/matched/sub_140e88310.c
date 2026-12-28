typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
u64 sub_140e88310(u64 **p){ u64 *it=p[0], *end=p[1]; while(it!=end){ u64 v=*it++; p[0]=it; if(v) return v; } return 0; }
