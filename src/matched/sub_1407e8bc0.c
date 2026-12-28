extern unsigned long g_tls; extern float g_a,g_b,g_c;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
typedef struct O O;
typedef struct VT { char p0[0x58]; int (*f58)(O*); } VT;
struct O { VT *vt; int p8,p12; int f10; char p1[0x38-0x14]; int f38; int p3c; int f40; char p2[0xb0-0x44]; float x,y,z; char p4[0xd0-0xbc]; int fd0; };
void *sub_1401c47b0(void*,int);
void sub_14073b080(void*);
void sub_1407e8bc0(O*o){
  int k=o->vt->f58(o);
  if(k!=-1){
    void **m=*(void***)(*(char**)*(void**)TlsGetValue(g_tls)+0x198);
    if(m){
      void *x=sub_1401c47b0(*m,k);
      if(x) sub_14073b080(x);
    }
  }
  if(o->f38){
    o->f38=0; o->fd0=0;
    o->x=g_a; o->y=g_b; o->z=g_c;
    o->f10=0; o->f40=0;
  }
}
