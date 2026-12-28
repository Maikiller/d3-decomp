typedef unsigned char u8;
struct E { const u8* name; char p[0x38-8]; };
struct T { struct E* v; long long n; };
#pragma code_seg(".aux")
static __forceinline int cmp(const u8* a,const u8* b){ while(*a==*b){ if(!*a) return 0; a++; b++; } return *a-*b; }
#pragma code_seg()
struct E* f(struct T* t, const u8* s){ struct E* e=t->v; struct E* end=e+t->n; for(;e!=end;e++) if(cmp(e->name,s)==0) return e; return 0; }
