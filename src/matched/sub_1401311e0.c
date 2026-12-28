typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
void f(char*t,int v){ unsigned n=*(unsigned*)(t+0x350)+1; *(unsigned*)(t+0x350)=n; if(n>=0x33) *(unsigned*)(t+0x350)=0;
 *(int*)(t+0x28+(u64)*(unsigned*)(t+0x350)*16)=0; *(u64*)(t+((u64)*(unsigned*)(t+0x350)+2)*16)=*(u64*)(t+0x10); *(int*)(t+0x28+(u64)*(unsigned*)(t+0x350)*16)=v; }
