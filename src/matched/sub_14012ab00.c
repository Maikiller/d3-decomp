/* flags: /O2 /TP /GS- /EHa */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
struct S { char d[16]; S(void*); ~S(); }; 
B sub_14012ab00(void *x, char *y){ S s(*(void**)(y+0x18)); return 1; }
