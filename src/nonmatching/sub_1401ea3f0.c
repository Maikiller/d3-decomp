typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
struct Ent{ char pad[0x208]; void* c; void* b; };

typedef int (*FN)(void*,Str*);
X int sub_14019cd20(Str*); X char* sub_140197d90(Str*); X int sub_1401e6590(char*,Str*);
X int sub_1401ea3f0(char* o, Str* s){
  if(sub_14019cd20(s)){
    if(sub_1401e6590(sub_140197d90(s),(Str*)(o+0x30))) return 1;
    for(u32 i=0;i<F(u64,o,0x478);i++){ void* c=F(Ent*,o,0x470)[i].c; if(((FN)F(void**,c,0)[0xb0/8])(c,s)) return 1; }
  }
  return 0;
}
