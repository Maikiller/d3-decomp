typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
int sub_140c21ca0(char*d,u64 n,const char*s){ u64 m; if(n>1){char c=*s; d[0]=c; d[1]=0;} else if(n>0) *d='\0'; m=n>1?n-1:0; if(m){ char*p=n>1?d+1:d; *p=0; } return 1; }
