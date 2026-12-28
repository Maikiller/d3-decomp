/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void a(void*,int);
int sub_1406dba40(char *p){ p[0x68]=1; a(p,0); return *(int*)(p+0x70)==0; }
