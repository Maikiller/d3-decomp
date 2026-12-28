typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
struct Ent{ char pad[0x208]; void* c; void* b; };

typedef void (*FN)(void*,Str*,void*,int*);
X Str* sub_1401ea850(char* o, Str* ret, void* x, int* h){
  for(int i=F(int,o,0x478)-1;i>=0;i--){
    Str t; void* c=F(Ent*,o,0x470)[i].c; ((FN)F(void**,c,0)[0x70/8])(c,&t,x,h);
    if(t.p!=sub_1401ba3b0()->p || !*h){ sub_1401ba4e0(ret,t.p,t.buf); return ret; }
  }
  Str* e=sub_1401ba3b0(); sub_1401ba4e0(ret,e->p,e->buf); return ret;
}
