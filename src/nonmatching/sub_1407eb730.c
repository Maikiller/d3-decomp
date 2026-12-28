extern float g_a,g_b,g_c;
typedef struct O O;
typedef struct VT { char p0[0x78]; unsigned (*f78)(O*); char p1[0x110-0x80]; void (*f110)(O*,int); } VT;
struct O { VT *vt; char p[0x30]; int f38; char p2[0xb0-0x3c]; float x,y,z; unsigned a,b,c; char p3[0x104-0xc8]; unsigned limit; int f108; };
void sub_1407eb730(O*o){
  unsigned r,l;
  o->x=g_a; o->y=g_b; o->z=g_c;
  r=o->vt->f78(o); l=o->limit;
  if(r>=l){
    o->f38=1; o->f108=0;
    *(unsigned*)&o->x=o->a; *(unsigned*)&o->y=o->b; *(unsigned*)&o->z=o->c;
    o->vt->f110(o,1);
  } else {
    l-=r;
    o->vt->f110(o, l<0x7f?l:0x7f);
  }
}
