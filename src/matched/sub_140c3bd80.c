/* flags: /O2 /TP /GS- /EHsc */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
typedef void (*F)(void); struct VT { F f[6]; }; extern VT *g; extern char flag;
void sub_140c3bd80(void){ if(flag){ g->f[5](); flag=0; } }
