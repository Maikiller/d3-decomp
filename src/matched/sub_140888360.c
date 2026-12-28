typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { int f; char p[0x194]; } E;
int sub_140888360(int*a,char*b){ if(a[0]==-1) return 0; return (*(E**)(b+0x28))[a[1]].f&1; }
