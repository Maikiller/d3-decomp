typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
#pragma code_seg(".text$mn")
extern "C" void sub_1404abe10(void*,int);
extern "C" void** d_g;
static void** get();
extern "C" void sub_1404abc80(int x){ void** p=get(); sub_1404abe10(*p,x); }
#pragma code_seg(".text$zz")
__declspec(noinline) static void** get(){ return (void**)d_g[0x16c]; }