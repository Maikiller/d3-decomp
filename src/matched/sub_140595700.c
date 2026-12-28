/* flags: /O2 /GS- */
extern int *g(void*,void*);
void sub_140595700(void *a, void *b, float v){ int *s=g(a,b); *s|=32; *(float*)((char*)s+40)=v; }
