typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
u32* sub_14016f280(u32 lenLimit,u32 curMatch,u32 pos,const u8*cur,u32*son,u32 cyc,u32 cycSize,u32 cut,u32*distances,u32 maxLen){
 u32*ptr0=son+(cyc<<1)+1; u32*ptr1=son+(cyc<<1); u32 len0=0,len1=0;
 for(;;){ u32 delta=pos-curMatch;
  if(cut--==0 || delta>=cycSize){ *ptr0=*ptr1=0; return distances; }
  { u32*pair=son+((cyc-delta+((delta>cyc)?cycSize:0))<<1); const u8*pb=cur-delta; u32 len=(len0<len1?len0:len1);
   if(pb[len]==cur[len]){ if(++len!=lenLimit && pb[len]==cur[len]) while(++len!=lenLimit) if(pb[len]!=cur[len]) break;
    if(maxLen<len){ *distances++=maxLen=len; *distances++=delta-1; if(len==lenLimit){*ptr1=pair[0]; *ptr0=pair[1]; return distances;} } }
   if(pb[len]<cur[len]){ *ptr1=curMatch; ptr1=pair+1; curMatch=*ptr1; len1=len; } else { *ptr0=curMatch; ptr0=pair; curMatch=*ptr0; len0=len; } } } }
