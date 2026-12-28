typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
typedef int (*FN)(void*);
X void sub_14051d280(void*,int); X int sub_1401f03d0(void*,void*); X void sub_1401f06f0(void*); X int sub_1401e64e0(void*,int*,void*);
X int sub_1401ebca0(char* o, int* ev, void* x){
  if(((FN)F(void**,o,0)[0xd8/8])(o)) return 1;
  switch(*ev){
  case 0: sub_1401f06f0(o); break;
  case 1: { int r=sub_1401f03d0(o,x); if(r) return r; break; }
  case 3: sub_14051d280(o+0x4dc,F(int,o,0x4d8)); break;
  }
  return sub_1401e64e0(o,ev,x);
}
