typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
typedef struct N{struct N *next;u32 key;u32 pad;int val;}N; typedef struct{char a[0x30];u64 n;N **buckets;}T;
int* sub_140924450(T *t,u32 k)
{
 N **b,*n,**prev;
 if(!t->buckets){ n=0; }
 else {
  u64 h=(u64)k*0xff51afd7ed558ccdULL;
  h=((h>>33)^h)*0xc4ceb9fe1a85ec53ULL;
  prev=&t->buckets[((h>>33)^h)&(t->n-1)];
  for(n=*prev;n;n=n->next){ if(k==n->key) break; prev=&n->next; }
  n=*prev;
 }
 return n?&n->val:0;
}
