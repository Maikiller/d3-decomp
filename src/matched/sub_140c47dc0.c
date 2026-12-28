typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
int sub_140c47dc0(char *p,char **end){ int n=0;
 while(*p>='0' && (u8)*p<='9'){ if(n<0x80) n=n*10+((u8)*p-'0'); p++; }
 if(n>0x80 || *p!='$') return 0; *end=p+1; return n; }
