/* flags: /O2 /GS- */
extern int *g(void*,void*);
void sub_140596080(void *a, void *b, float v){ int *s=g(a,b); *s|=16; *(float*)((char*)s+36)=v; }
