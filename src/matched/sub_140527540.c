/* flags: /O2 /GS- */
extern void *a(void*); extern void b(void*,void*);
void sub_140527540(char *p){ b(p, a(*(void**)(p+8))); }
