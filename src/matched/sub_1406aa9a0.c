typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
void sub_1406aa9a0(int*a,i64 top,i64 hole,int*v){ while(hole>top){ i64 p=(hole-1)>>1; if(!(a[p]<*v)) break; a[hole]=a[p]; hole=p; } a[hole]=*v; }
