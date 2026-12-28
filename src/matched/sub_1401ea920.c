typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
X void sub_1401ea850(char*,Str*,void*,int*);
X Str* sub_1401ea920(char* o, Str* ret, void* x, int* h){
  Str t;
  if(!(F(u8,o,0x18)&4)) { Str* e=sub_1401ba3b0(); sub_1401ba4e0(ret,e->p,e->buf); return ret; }
  sub_1401ea850(o,&t,x,h);
  if(t.p==sub_1401ba3b0()->p && *h) { Str* e=sub_1401ba3b0(); sub_1401ba4e0(ret,e->p,e->buf); return ret; }
  sub_1401ba4e0(ret,t.p,t.buf); return ret;
}
