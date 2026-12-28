typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct{void*p; int pad; int x,y,z;}T;
T* sub_1405df1c0(T*t,void*p,int*s){ t->p=p; t->x=s[0]; t->y=s[1]; t->z=s[2]; return t; }
