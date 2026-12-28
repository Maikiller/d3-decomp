typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Rc{ float x0,y0,x1,y1; };
X Rc* sub_1401eb900(char*); X int sub_140eabfb0(Rc*,Rc*,Rc*);

struct Pt{ float x,y; };
X void sub_1401e25b0(void*,Pt*);
X int sub_1401ec070(char* o, void* p){
  if(F(u8,o,0x18)&4){
    Pt v; sub_1401e25b0(p,&v);
    Rc a=*(Rc*)(o+0x498); Rc r;
    sub_140eabfb0(&a,sub_1401eb900(o),&r);
    if(v.x>=r.x0 && v.x<=r.x1 && v.y>=r.y0 && v.y<=r.y1) return 1;
  }
  return 0;
}
