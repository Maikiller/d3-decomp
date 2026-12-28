/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
struct S { char pad[0x2c0]; void (**v)(void*,int,int,void*,void*); };
typedef void (*F)(void*,int,int,void*,void*);
void sub_140d7dad0(char *p, int a, void *b, void *c){ (*(F*)(*(char**)(p+0x2c0)+0xe0))(p,0,a,b,c); }
