typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct E E; struct E { E* next; u64 a; int b; void* val; };
void* sub_140ae2430(u64* m, u64* k){ E** t=(E**)m[1]; E** prev; E* e; int b; u64 a;
 if(!t) return 0; b=*(int*)(k+1); a=k[0]; prev=&t[(a*0xffff+b)&(m[0]-1)];
 for(e=*prev;e;e=e->next){ if(a==e->a && b==e->b) break; prev=(E**)e; }
 e=*prev; if(!e) return 0; return e->val; }
