typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_140175470(void*,u64);
extern "C" void sub_140e39810(char* s){ void* p=*(void**)(s+8); if(p) sub_140175470(p,0xb0); }
