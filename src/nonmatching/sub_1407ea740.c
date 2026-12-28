extern float g_a,g_b,g_c;
typedef struct O O;
int sub_1408e83f0(int);
void sub_1407e84a0(O*,int);
typedef struct VT { char p0[0x58]; int (*f58)(O*); char p1[0x110-0x60]; void (*f110)(O*,int); } VT;
struct O { VT *vt; unsigned int n; char p[0x2c-0xc]; unsigned int flags; char p2[0xb0-0x30]; float x,y,z; };
void sub_1407ea740(O*o){
  o->x=g_a; o->y=g_b; o->z=g_c;
  if(o->flags&0x400000){
    if(!sub_1408e83f0(o->vt->f58(o))){ sub_1407e84a0(o,-1); return; }
  }
  if(o->flags&0x800000){
    o->vt->f110(o, o->n<3?o->n:3);
  } else o->vt->f110(o,o->n);
}
