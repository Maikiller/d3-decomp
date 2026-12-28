struct Mgr { char pad[0xa20]; void *tbl; };
extern Mgr *g_mgr; extern int g_ida, g_idb; extern void *g_h, *g_w;
void sub_1404decd0(void*,void*);
void sub_1404deb80(void*,void*);
char *sub_1401ba7f0(void*,int);
struct L { char p[0x14]; int n; };
L *sub_1406fe1c0(void*,unsigned,int);
void sub_1406ff870(void*,L**);
struct B { virtual ~B(); };
inline B::~B(){}
struct O : B { char p[0x3064]; int na; int nb; char p2[8]; int id; virtual ~O(); };
O::~O(){
  int i;
  for(i=0;i<na;i++){ void**s=(void**)((char*)this+0x88+i*0xb0); if(*s){ sub_1404decd0(g_h,*s); *s=0; } }
  for(i=0;i<nb;i++){ void**s=(void**)((char*)this+0x2c08)+i; sub_1404decd0(g_h,*s); *s=0; }
  for(i=0;i<na;i++){ void**s=(void**)((char*)this+0x80+i*0xb0); sub_1404deb80(g_h,*s); *s=0; }
  int k=id; if(k==g_ida) k=g_idb;
  char *r=sub_1401ba7f0(g_mgr->tbl,k);
  char *v=*(char**)(r+0x1c8);
  L *l=sub_1406fe1c0(g_w,*(unsigned*)(r+0x168),0);
  for(i=0;i<l->n;i++){ void**a=*(void***)(v+0xe0); if(a[i]==this) a[i]=0; }
  sub_1406ff870(g_w,&l);
}
