typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#include <string>
typedef std::string Str;
struct O { u64 v; Str s; u32 a; };
extern "C" void sub_14013b830(O *o){ o->s.clear(); *(u64*)((char*)o+0x28)=0; *(u32*)((char*)o+0x30)=60000; }
