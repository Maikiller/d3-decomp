struct Mgr { char pad[0xa20]; void *tbl; };
extern Mgr *g_mgr; extern int g_ida, g_idb;
char *sub_1401ba7f0(void*,int);
static __forceinline char *look(int id){
  if(id==g_ida) id=g_idb;
  return sub_1401ba7f0(g_mgr->tbl,id);
}
struct B { virtual ~B(){} };
struct O : B { int id; int pad; int idx; virtual ~O(); };
O::~O(){
  if(idx!=-1){
    char *r=look(id);
    (*(void***)(*(char**)(r+0x1c8)+0xe0))[idx]=0;
  }
}
