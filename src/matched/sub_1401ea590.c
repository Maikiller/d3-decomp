typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
struct Ent{ char pad[0x208]; void* c; void* b; };

typedef Str* (*FN)(void*); typedef int (*FN2)(void*);
X Str* sub_1401ea590(char* o){
  for(int i=F(int,o,0x478)-1;i>=0;i--){ void* c=F(Ent*,o,0x470)[i].c; Str* r=((FN)F(void**,c,0)[0x10/8])(c); if(r->p!=sub_1401ba3b0()->p) return r; }
  if(((FN2)F(void**,o,0)[1])(o) && (F(u8,o,0x18)&1)) return (Str*)(o+0x30);
  return sub_1401ba3b0();
}
