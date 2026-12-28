typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
X const char* g_141482b80; X char* sub_140197d90(Str*);
X int sub_1401e6590(char* o, Str* cur){
  Str* s=(Str*)(o+0x30);
  int r=0;
  Str t; sub_1401ba4e0(&t,s->p,s->buf);
  while(t.p!=sub_1401ba3b0()->p && t.p!=g_141482b80 && !r){
    if(cur->p==t.p) r=1;
    else { Str* n=(Str*)(sub_140197d90(&t)+0x238); if(&t!=n) sub_1401ba4e0(&t,n->p,n->buf); }
  }
  return r;
}
