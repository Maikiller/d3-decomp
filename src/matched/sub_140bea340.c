/* flags: /O2 /GS- */
extern unsigned char g_f; extern void g(void*, void*, unsigned char);
void *sub_140bea340(void *r, void **p){ g(r, *p, g_f); return r; }
