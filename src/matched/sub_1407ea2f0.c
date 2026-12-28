typedef struct { float x,y; } V2;
typedef struct { float x,y,z; unsigned w; } V4;
typedef struct O O;
typedef struct VT { char p0[0x50]; void (*f50)(O*,V4*); char p1[0x98-0x58]; void (*f98)(O*,V4*); char p2[0x108-0xa0]; void (*f108)(O*,V4*,int,int,int); } VT;
struct O { VT *vt; char p[0x24]; unsigned char flags; };
void sub_1407e5b10(O*,int,V4*);
void sub_1407ea2f0(O*o,int n){
  struct { V4 a,r,b; } s;
  o->vt->f50(o,&s.b);
  sub_1407e5b10(o,n,&s.a);
  s.r=s.b; s.r.x+=s.a.x; s.r.y+=s.a.y; s.r.z+=s.a.z;
  if(!(o->flags&0x40)) o->vt->f98(o,&s.r);
  o->vt->f108(o,&s.r,0,0,1);
}
