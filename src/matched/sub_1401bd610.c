typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
struct W{ virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v48(int); };
struct N{ char pad[0xd8]; N* prev; N* next; };
struct L{ N* head; N* tail; int count; void* pool; };
X void sub_140195d30(void*,int);
X void sub_1401be770(L*,N*);
X char g_1416280f0;
X W* sub_1401983c0(void*);
X void sub_1401bd610(char* o){
  if(F(int,o,0x18)){
    L* l=(L*)(o+8);
    sub_140195d30(o+0x60,1);
    while(l->count){ N* n=l->head; l->head=n->next; if(!l->head) l->tail=0; else l->head->prev=0; sub_1401be770(l,n); }
  }
  Str* e=sub_1401ba3b0(); Str* d=(Str*)(o+0x60);
  if(d!=e) sub_1401ba4e0(d,e->p,e->buf);
  sub_1401983c0(&g_1416280f0)->v48(0);
}
