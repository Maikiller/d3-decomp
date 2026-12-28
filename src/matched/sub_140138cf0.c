typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
void f(char*s,int a,int b){ int x=*(int*)(s+0x90); if(x<0||x>a) *(int*)(s+0x90)=a; x=*(int*)(s+0x94); if(x<0||x<b) *(int*)(s+0x94)=b; }
