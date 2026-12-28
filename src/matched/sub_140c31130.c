/* flags: /O2 /TP /GS- /EHsc */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
struct S { char d[16]; }; extern void g(S*, void*, int);
void sub_140c31130(char *p){ S s; p[0x1cf]=0; g(&s,p,6); }
