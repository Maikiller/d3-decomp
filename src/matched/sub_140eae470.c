typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
typedef struct{float c[3]; float e[3];}B; int sub_140eae470(B*b,float*p){ if(p[0]<b->c[0]-b->e[0] || p[0]>b->c[0]+b->e[0]) return 0; if(p[1]<b->c[1]-b->e[1] || p[1]>b->c[1]+b->e[1]) return 0; if(p[2]<b->c[2]-b->e[2] || p[2]>b->c[2]+b->e[2]) return 0; return 1; }
