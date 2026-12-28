/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void *a(void); extern void b(void*,int);
void sub_14035a8a0(void *x, int y, void *z){ if(!z) z=a(); b(z,y); }
