/* flags: /O2 /TP /GS- /EHsc */
struct Id { __int64 a; }; extern void *g_mgr; extern void h(void*, Id*);
extern "C" void sub_14018c9d0(Id *p){ Id id; id.a = p->a; __try { h(g_mgr, &id); } __finally { } }
