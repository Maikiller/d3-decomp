typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { int v[44]; } T;
void sub_140394540(void* a, T* t) { int i,j; for(i=0;i<3;i++) for(j=0;j<44;j++) t[i].v[j]=1; }
