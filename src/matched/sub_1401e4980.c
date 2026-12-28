typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct B{ char d[0x18]; }; 
X void* vt_1401e4980[]; X void sub_140257bb0(int); X void sub_1401756f0(void*,int); X void sub_14017db80(void*); X void sub_140175470(void*,u64);
struct Cb{ char pad[0x18]; void (*fn)(void*); };
X void sub_1401e4980(char* o){
  F(void*,o,0)=vt_1401e4980;
  int id=F(int,o,0x450);
  if(id!=-1 && (F(u8,o,0x18)&0x10)) sub_140257bb0(id);
  Cb* c=F(Cb*,o,8);
  if(c && c->fn) c->fn(o+0x30);
  sub_1401756f0(F(void*,o,8),0);
  void* p=F(void*,o,0x460);
  if(p){ sub_14017db80(p); sub_140175470(p,0x18); }
  F(void*,o,0x460)=0;
  p=F(void*,o,0x468);
  if(p){ sub_14017db80(p); sub_140175470(p,0x18); }
  F(void*,o,0x468)=0;
}
