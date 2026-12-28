typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
u32* sub_14016f740(u32 lenLimit,u32 curMatch,u32 pos,const u8*cur,u32*son,u32 cyc,u32 cycSize,u32 cut,u32*distances,u32 maxLen){
 son[cyc]=curMatch;
 for(;;){ u32 delta=pos-curMatch;
  if(cut--==0 || delta>=cycSize) return distances;
  { const u8*pb=cur-delta; curMatch=son[cyc-delta+((delta>cyc)?cycSize:0)];
   if(pb[maxLen]==cur[maxLen] && *pb==*cur){ u32 len=0; while(++len!=lenLimit) if(pb[len]!=cur[len]) break;
    if(maxLen<len){ *distances++=maxLen=len; *distances++=delta-1; if(len==lenLimit) return distances; } } } } }
