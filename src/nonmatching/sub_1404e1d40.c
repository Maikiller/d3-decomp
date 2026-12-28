typedef struct { char pad[0xa20]; void *tbl; } Mgr;
extern Mgr *g_mgr; extern int g_ida, g_idb; extern unsigned long g_tls;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
char *sub_1401ba7f0(void*,int);
void *sub_1401c47b0(void*,int);
int sub_140736ff0(void*);
int sub_1404e1d40(char*o){
  int id=*(int*)(o+0x1d8); Mgr *g=g_mgr; char *r; int k;
  if(id==g_ida) id=g_idb;
  r=sub_1401ba7f0(g->tbl,id); k=*(int*)(r+0x88);
  if(k!=-1){
    void **m=*(void***)(*(char**)*(void**)TlsGetValue(g_tls)+0x198);
    if(m){
      void *x=sub_1401c47b0(*m,k);
      if(x) return sub_140736ff0(x);
    }
  }
  if(*(int*)(r+0x98)==0) return *(int*)(r+0xf4);
  return -1;
}
