/* flags: /O2 /TP /GS- /EHsc */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern "C" void *memset(void*,int,unsigned __int64); 
#pragma function(memset)
int sub_140cc6ea0(char **p){ memset(*p+0x224,0,0x200); return 0; }
