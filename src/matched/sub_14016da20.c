typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define up(x) towu(x)
#define towu(x) ((u16)((x)-'a')<=25?(u16)((x)-32):(u16)(x))
int sub_14016da20(u16*s,u32*a,u32*b){ if(up(s[0])=='H'){ if(up(s[1])=='C'){ u32 v=s[2]-'0'; if(v-4==0 && s[3]==0){*a=0;*b=v;return 1;} } }
 else if(up(s[0])=='B'){ if(up(s[1])=='T'){ u32 v=s[2]-'0'; if(v-2<=2 && up(s[3])==0){*a=1;*b=v;return 1;} } } return 0;}

