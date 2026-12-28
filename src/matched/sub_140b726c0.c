/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern I g(void*, I*, int);
I sub_140b726c0(void *a, int b){ I x=1; return g(a,&x,b)+1; }
