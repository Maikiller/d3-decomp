typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
int sub_14014eca0(char*p,char*q,u32 f){
 if(f&0x200){ if((D(q,0x18)&0xff00) && !(f&0x400)) return 0xa0; return 0x38; }
 if((B(p,0x134)&0x10) && (f&4)){ if((D(q,0x18)&0xff00) && !(f&0x400)) return 0xa0; return 0x30; }
 if((D(q,0x18)&0xff00) && !(f&0x400)) return 0x70; return 0x20;}
