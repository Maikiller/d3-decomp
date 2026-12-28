typedef unsigned __int64 u64;
__forceinline unsigned char enc(unsigned char c,u64 v){ return v ? (c|0x80) : c; }
int f(unsigned char *o, u64 v){ int n=0; if(v){ __int64 i=0; do { if(i>=4) break; unsigned char c=v&0x7f; v>>=7; o[i]=enc(c,v); n++; i++; } while(v); } return n; }
