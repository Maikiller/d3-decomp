/* flags: /O2 /GS- */
extern void g(void*,int);
void sub_140bb9a20(char *s){ g(*(void**)(s+8), *(int*)(s+16)); *(int*)(s+16)=0; }
