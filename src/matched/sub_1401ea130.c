typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
struct Ent{ Str s; void* a; void* b; };
struct Vec{ Ent* data; u64 n; };
X int sub_1401e43b0(Vec*,Ent*); X void sub_1401ead20(char*);

X int sub_1401ea130(char* o, char* src){
  Str* s=(Str*)(src+0x30);
  Ent e; sub_1401ba4e0(&e.s,s->p,s->buf); e.a=0; e.b=0;
  int i=sub_1401e43b0((Vec*)(o+0x470),&e);
  if(i<0) return 0;
  ((Vec*)(o+0x470))->data[i].b=src;
  sub_1401ead20(o); return 1;
}
