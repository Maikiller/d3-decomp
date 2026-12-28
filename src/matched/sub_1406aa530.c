typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
void sub_1406aa530(int*f,int*l){ int*i; for(i=f+1;i!=l;++i){ int v=*i; int*j=i; while(j!=f && v<j[-1]){ *j=j[-1]; --j; } *j=v; } }
