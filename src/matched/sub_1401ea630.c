typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
typedef int (*FN)(void*,int*,void*);
X int sub_1401d0110(void*); X int sub_1401d0100(void*); X int sub_1401e64e0(void*,int*,void*);
X int sub_1401ea630(char* o, int* ev, void* x){
  switch(*ev){
  case 1: if(sub_1401d0110(x) || sub_1401d0100(x)) return ((FN)F(void**,o,0)[0xd8/8])(o,ev,x); break;
  case 2: break;
  case 0: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
    if(((int(*)(void*))F(void**,o,0)[0xd8/8])(o)) return 1; break;
  }
  return sub_1401e64e0(o,ev,x);
}
