/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void g(void*,int) ;
void sub_140beffb0(char *p){ if(p[8]){ __try { char *q=*(char**)p; g(q+0xb0, *(int*)(q+0x38)); } __finally { } } }
