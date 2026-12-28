typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
u8 sub_1401381c0(void*,u64,u64);
void f(char*p){ void*o=*(void**)(p+8); if(o) *(int*)(p+0x28)=sub_1401381c0(o,*(u64*)(p+0x10),*(u64*)(p+0x18))?1:2; else *(int*)(p+0x28)=4; }
