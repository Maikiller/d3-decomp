typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
i64 sub_140115d80(void*);
i64 f(char*p){ if(p[0x28]) return *(i64*)(p+0x10); if(!*(void**)(p+0x20)) return 0; return sub_140115d80(*(void**)(p+0x20))*(i64)*(int*)(p+0x18); }
