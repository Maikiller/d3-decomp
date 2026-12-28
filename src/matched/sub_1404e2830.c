struct Mgr { char pad[0xa20]; void *tbl; };
extern struct Mgr *g_mgr; extern int g_ida, g_idb; extern unsigned long g_tls;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
char *sub_1401ba7f0(void*,int);
int sub_140429900(void*);
int sub_14042a3b0(void*,int,int*);
void *sub_1401c4770(void*,unsigned short);
void sub_1407771c0(void*);
void sub_1404e2440(void*,int);
void sub_1404e2830(char*o){
  if(!(*(int*)(o+0x2c)&0x800)){
    int id=*(int*)(o+0x1d8); struct Mgr*g=g_mgr; char*r; int*p;
    if(id==g_ida) id=g_idb;
    r=sub_1401ba7f0(g->tbl,id);
    if(*(int*)(r+0x88)!=-1){
      int k=-1;
      if(sub_140429900(r)){
        p=(int*)(o+0x24);
        if(!sub_14042a3b0(r,*p,&k) || k==-1) goto out;
      } else p=(int*)(o+0x24);
      { void **m=*(void***)(*(char**)*(void**)TlsGetValue(g_tls)+0x198);
        sub_1407771c0(sub_1401c4770(*m,(unsigned short)*(int*)(r+0x88))); }
out:
      *p=-1; return;
    }
  }
  sub_1404e2440(o,0x11000);
  *(int*)(o+0x24)=-1;
}
