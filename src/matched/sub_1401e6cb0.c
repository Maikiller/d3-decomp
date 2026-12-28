typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
typedef void (*FN)(void*);
X int sub_14019cd20(Str*); X void* sub_140197da0(Str*); X void sub_1401eac00(void*,Str*); X void sub_1401ea1f0(void*,Str*);
X void sub_1401e6cb0(char* o, Str* n){
  Str* s=(Str*)(o+0x238);
  if(n->p!=s->p){
    if(sub_14019cd20(s)) sub_1401eac00(sub_140197da0(s),(Str*)(o+0x30));
    if(s!=n) sub_1401ba4e0(s,n->p,n->buf);
    sub_1401ea1f0(sub_140197da0(n),(Str*)(o+0x30));
    ((FN)F(void**,o,0)[0x50/8])(o);
  }
}
