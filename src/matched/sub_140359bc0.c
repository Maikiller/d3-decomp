typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
u32 sub_140359bc0(char* p, u32 f) { char* o=*(char**)(p+0x88); if(o && (*(u8*)(o+0x18)&4)){ if(*(int*)(o+0xc7c)) return ~f&1; if(*(int*)(o+0xc80)) return ~(f>>2)&1; return ~(f>>1)&1; } return 0; }
