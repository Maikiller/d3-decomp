typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
void sub_1408a43b0(char*a,int*b){ *(int*)a=0; *(int*)(a+0x20)=b[0]; *(int*)(a+0x24)=b[1]; *(__int64*)(a+0x28)=-1; *(__int64*)(a+0x18)=-1; *(u64*)(a+4)=0x3f800000; *(u64*)(a+0xc)=0; *(int*)(a+0x14)=0; }
