#include <string.h>
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
void sub_140178d00(char *s,const char *set,char r){ u64 n=(u32)strlen((const char*)s); u64 m=(u32)strlen((const char*)set); u64 i,j; for(i=0;i<n;i++) for(j=0;j<m;j++) if(s[i]==set[j]) s[i]=r; }
