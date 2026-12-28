typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
i64 f(i64 n,char*p){ int c; if(!p) return n; if(*(char**)(p+0x40)) p=*(char**)(p+0x40); c=*(int*)(p+0xb4);
 if(c && n>0) return (((n-1)/c+1)<<4)+n; return n; }
