typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
#define P(b,o) (*(char**)((char*)(b)+(o)))
char* sub_140175880(void*, u64, u64, int);
int sub_1404d8840(char* p){
 u32 n=*(u32*)(p+0x100); u32 max=0xfffe; if(n>=max) return 0;
 n*=2; if(n<max) max=n;
 *(char**)(p+0x120)=sub_140175880(P(p,0x120), *(u64*)(p+0x128), (u64)max*0x2b18, 0x80);
 for(u16 i=*(u16*)(p+0x100); i<max; ){ char* e=P(p,0x120)+(u64)i*0x2b18; ++i; *(u32*)e=0xffffffff; *(u16*)(e+0x4)=i; }
 *(u16*)(P(p,0x120)+(u64)(max-1)*0x2b18+0x4)=0xffff;
 *(u16*)(p+0x112)=*(u16*)(p+0x100);
 *(u32*)(p+0x114)=max-*(u32*)(p+0x100);
 *(u32*)(p+0x100)=max;
 return 1;
}
