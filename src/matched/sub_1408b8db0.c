typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
u64* sub_1408b8db0(u64*a,char*b){ a[0]=0; a[1]=0; *(int*)(a+2)=0; a[0]=*(u64*)(b+0x18); a[1]=*(u64*)(b+0x20); *(int*)(a+2)=*(int*)(b+0x28); return a; }
