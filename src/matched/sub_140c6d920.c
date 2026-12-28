typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
u64 sub_140c6d920(char*d,const char*s){ u64 i; for(i=0;i<64;i++){ d[i]=*s; if(!*s++) break; } d[i]='\n'; return i+1; }
