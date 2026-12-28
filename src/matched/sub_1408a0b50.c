typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct N N; struct N { char p[0x70]; N* parent; u32 n; u32 pad; N* c[1]; };
void sub_1408a0b50(N*a,N*b){ if(a->parent!=b){ if(a->parent){ u32 i; for(i=0;i<a->parent->n;i++) if(a->parent->c[i]==a){ a->parent->c[i]=a->parent->c[a->parent->n-1]; a->parent->n--; break; } }
 if(b){ b->c[b->n++]=a; } a->parent=b; } }
