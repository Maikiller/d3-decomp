/* flags: /O2 /GS- */
typedef struct { __int64 a; } Id; extern void *g_mgr; extern void h(void*, Id*);
void sub_1401ff790(Id *p){ Id id; id.a = p->a; __try { h(g_mgr, &id); } __finally { } }
