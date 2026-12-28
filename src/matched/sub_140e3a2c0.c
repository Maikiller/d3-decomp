/* flags: /O2 /TP /GS- /EHsc */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
typedef unsigned char B; extern B a(void*);
bool sub_140e3a2c0(char *p){ if(*(I*)(p+0x20)) return a(p)!=0; return false; }
