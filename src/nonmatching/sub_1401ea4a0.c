typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Ent{ char pad[0x208]; void* c; void* b; };

typedef int (*FN)(void*,int*,void*);
X int sub_1401e4ba0(void*,int*,void*);
X int sub_1401ea4a0(char* o, int* ev, void* x){
  if((u32)*ev>2){
    for(int i=F(int,o,0x478)-1;i>=0;i--){ void* c=F(Ent*,o,0x470)[i].c; if(sub_1401e4ba0(c,ev,x) && ((FN)F(void**,c,0)[0x58/8])(c,ev,x)) return 1; }
  } else {
    for(void* c=F(void*,o,0x490);c;c=F(void*,c,0x28)){ if(sub_1401e4ba0(c,ev,x) && ((FN)F(void**,c,0)[0x58/8])(c,ev,x)) return 1; }
  }
  return 0;
}
