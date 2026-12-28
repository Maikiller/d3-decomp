typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#include <string>
typedef std::string Str;
struct O { u64 v; Str *s; };
extern "C" void sub_14013b8b0(O *o){ o->s->clear(); *(u32*)((char*)o+0x50)=0; *((char*)o+0x78)=0; *((char*)o+0x80)=0; }
