typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
int sub_14016e780(char*p,u8 c,u64 n){u64 pos=Q(p,0x20); if(n>Q(p,0x18)-pos){B(p,0x28)=1; return 0x80004005;} while(n){ B(P(p,0x10),pos)=c; ++Q(p,0x20); pos=Q(p,0x20); n--; } return 0;}
