void D(void*, unsigned __int64);
void VD(void*, unsigned __int64, unsigned __int64, void*);
void dt(void*);
struct S{ char p[0x20]; char*a; };
void f(S*s){
  if(s->a){ unsigned __int64*h=(unsigned __int64*)s->a-1; VD(s->a,0x230,*h,dt); D(h,*h*0x230+8); } s->a=0;
}
