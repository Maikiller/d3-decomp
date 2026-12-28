typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{char* p; u64 n;} E; struct S{E** a; int n;};
void sub_14064c610(struct S* s){ int i; for(i=0;i<s->n;i++){ E* e=s->a[i]; *e->p=0; e->n=0; } s->n=0; }
