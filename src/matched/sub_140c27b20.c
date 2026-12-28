typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u8 p0[0x44]; u32 wsize; u8 p1[4]; u32 wmask; u8 *window; u8 p2[8]; u16 *prev; u8 p3[0x94-0x68]; u32 strstart; u32 match_start; u32 lookahead; int prev_length; u32 max_chain; u8 p4[0xb4-0xa8]; u32 good_match; int nice_match;} S;
u32 sub_140c27b20(S *s,u32 cur){
 u32 chain=s->max_chain;
 u8 *scan=s->window+s->strstart;
 u8 *match; int len;
 int best=s->prev_length;
 int nice=s->nice_match;
 u32 limit=s->strstart>(u32)(s->wsize-262)?s->strstart-(u32)(s->wsize-262):0;
 u16 *prev=s->prev;
 u32 wmask=s->wmask;
 u8 *strend=s->window+s->strstart+258;
 u8 e1=scan[best-1];
 u8 e=scan[best];
 if((u32)s->prev_length>=s->good_match) chain>>=2;
 if((u32)nice>s->lookahead) nice=s->lookahead;
 do{
  match=s->window+cur;
  if(match[best]!=e || match[best-1]!=e1 || *match!=*scan || *++match!=scan[1]) continue;
  scan+=2; match++;
  do{ }while(*++scan==*++match && *++scan==*++match && *++scan==*++match && *++scan==*++match &&
             *++scan==*++match && *++scan==*++match && *++scan==*++match && *++scan==*++match && scan<strend);
  len=258-(int)(strend-scan);
  scan=strend-258;
  if(len>best){ s->match_start=cur; best=len; if(len>=nice) break; e1=scan[best-1]; e=scan[best]; }
 }while((cur=prev[cur&wmask])>limit && --chain!=0);
 if((u32)best<=s->lookahead) return best;
 return s->lookahead; }
