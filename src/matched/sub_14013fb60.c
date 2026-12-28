typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
void sub_140151c80(void*,int,void*,u8);
u8 f(void*a,char*p){ void**s=*(void***)(p+0x38); void*d=s[1]; if(!d) d=s[2]; sub_140151c80(*(void**)(p+8),*(int*)(p+0x58),d,(*(unsigned*)(p+0x20)>>2)&1); return 1; }
