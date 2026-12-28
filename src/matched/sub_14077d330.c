/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern int a(int); extern int *b(int);
void sub_14077d330(void *x, int y, int *o){ *o = b(a(y))[1]; }
