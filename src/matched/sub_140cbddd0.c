typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long i64;
typedef struct L{u64 a,b,c;}L;
int sub_140cbddd0(u64* p,u64 x,int c,int d,int e,int f,u8 g){ if(c>=0 && d>=0 && f>=1){ *(int*)((u8*)p+0x1c)=f; *(int*)((u8*)p+0x18)=e; *((u8*)p+0x28)=g; { u64* q=p+9; q[1]=(u64)q; q[0]=(u64)q; p[0]=x; q[2]=0; q=p+6; q[1]=(u64)q; q[0]=(u64)q; q[2]=0; } *(int*)(p+4)=c; *(int*)((u8*)p+0x24)=d; p[2]=0; return 0; } return 0x1f; }
