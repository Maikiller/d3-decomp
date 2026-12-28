#include <xmmintrin.h>
struct Mgr { char pad[0xa20]; void *tbl; };
extern struct Mgr *g_mgr; extern int g_ida, g_idb;
char *sub_1401ba7f0(void*,int);
int sub_140429900(void*);
int sub_1407e72a0(void*);
void sub_1404290d0(void*,int);
typedef struct { unsigned __int64 a; unsigned b; } V;
void sub_140429cf0(void*,float,float,int,int,float,int,V*);
void sub_1404e4610(char*o){
  int id=*(int*)(o+0x1d8); struct Mgr*g=g_mgr; char*r;
  if(id==g_ida) id=g_idb;
  r=sub_1401ba7f0(g->tbl,id);
  if(sub_140429900(r)){
    float f=*(float*)(o+0x10);
    V v; v.a=0; v.b=0;
    if(*(int*)(o+0x24)==-1 && sub_1407e72a0(o)) sub_1404290d0(r,0);
    sub_140429cf0(r,f,*(float*)(o+0x1f0),*(int*)(o+0x1f8),*(int*)(o+0x1f4),*(float*)(o+0x1fc),0,&v);
    *(int*)(o+0x1f8)=0;
  }
}
