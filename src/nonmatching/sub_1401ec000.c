typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Rc{ float x0,y0,x1,y1; };
X Rc* sub_1401eb900(char*); X int sub_140eabfb0(Rc*,Rc*,Rc*);

X int sub_1401ec000(char* o){
  Rc a=*(Rc*)(o+0x498); Rc r;
  if(sub_140eabfb0(&a,sub_1401eb900(o),&r) && r.x1-r.x0>=1e-6f && r.y1-r.y0>=1e-6f) return 0;
  return 1;
}
