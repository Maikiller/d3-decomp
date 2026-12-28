typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct O O; struct O{ void (**vt)(O*,int); };
void sub_140eb7640(O **p){ if(*p) (*p)->vt[0](*p,1); *p=0; }
