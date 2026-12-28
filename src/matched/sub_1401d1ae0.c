typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Pt{ float x,y; }; struct Rc{ int l,t,r,b; };
X int sub_1401d1a90(void*,Pt*); X void sub_1401c9790(Rc*); X void sub_1401e2630(Pt*,void*);
X int sub_1401d1ae0(void* a, void* b, int t){
  Pt p;
  if(!sub_1401d1a90(a,&p)) return 0;
  if(t!=7){
    Rc r; sub_1401c9790(&r);
    if(!(p.x>=(float)r.l && p.x<(float)r.r && p.y>=(float)r.t && p.y<(float)r.b)) return 0;
  }
  sub_1401e2630(&p,b); return 1;
}
