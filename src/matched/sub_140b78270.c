/* flags: /O2 /TP /GS- /EHsc */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void g(void*,void*); struct S { unsigned __int64 tag; void *d; };
void sub_140b78270(S *p){ if(!(*(B*)p & 1)){ __try { g((void*)(p->tag & ~1i64), p->d); } __finally { } } }
