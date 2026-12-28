typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
struct W{ virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v48(int); };
X void sub_140200510(char*); X void sub_1401ba5a0(Str*,char*,const char*); X int sub_14019cd20(Str*); X W* sub_140197f60(Str*);
X void sub_1403be680(W*); X void sub_1403be170(W*); X void sub_1404d2c00(int);
X char g_140fec5c8[];
X void sub_1402003d0(char* o){
  sub_140200510(o);
  Str s; sub_1401ba5a0(&s,F(char*,o,8)+0x30,g_140fec5c8);
  if(sub_14019cd20(&s)){ W* w=sub_140197f60(&s); w->v48(0); sub_1403be680(w); sub_1403be170(w); }
  if(F(int,o,0xbc)!=-1){ sub_1404d2c00(F(int,o,0xbc)); F(int,o,0xbc)=-1; }
}
