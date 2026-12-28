/* flags: /O2 /GS- */
extern void g(void*,int);
void sub_140c081b0(char *s){ g(*(void**)(s+8), *(int*)(s+16)); *(int*)(s+16)=0; }
