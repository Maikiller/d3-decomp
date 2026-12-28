typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
X void sub_1401ea790(char*,Str*,void*); X int sub_1401ec070(char*,void*); X int sub_1401eb340(char*,void*);
X Str* sub_1401ebe50(char* o, Str* ret, void* a){
  if(F(u8,o,0x18)&4){
    Str t; sub_1401ea790(o,&t,a);
    if(t.p!=sub_1401ba3b0()->p){ sub_1401ba4e0(ret,t.p,t.buf); return ret; }
    if(sub_1401ec070(o,a) && sub_1401eb340(o,a)){ Str* s=(Str*)(o+0x30); sub_1401ba4e0(ret,s->p,s->buf); return ret; }
  }
  Str* e=sub_1401ba3b0(); sub_1401ba4e0(ret,e->p,e->buf); return ret;
}
