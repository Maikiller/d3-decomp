typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
X int sub_1401ec070(char*,void*); X int sub_1401fd530(char*,void*,int,int);
X Str* sub_1401fa580(char* o, Str* ret, void* x){
  if(!(F(u8,o,0x18)&4)){ Str* e=sub_1401ba3b0(); sub_1401ba4e0(ret,e->p,e->buf); return ret; }
  int r; int done=0;
  if(F(u8,o,0xc58)&0x20){ done=1; r=sub_1401ec070(o,x); if(r) { Str* s=(Str*)(o+0x30); sub_1401ba4e0(ret,s->p,s->buf); return ret; } }
  if(F(u8,o,0xc58)&0x10){
    if(!done) r=sub_1401ec070(o,x);
    if(r && sub_1401fd530(o,x,0,0)) { Str* s=(Str*)(o+0x30); sub_1401ba4e0(ret,s->p,s->buf); return ret; }
  }
  { Str* e=sub_1401ba3b0(); sub_1401ba4e0(ret,e->p,e->buf); return ret; }
}
