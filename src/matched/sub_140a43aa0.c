typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" int sub_140a43a40(void*);
struct S{int v;}; extern "C" u64 sub_140a43aa0(void* self){ S s; s.v=sub_140a43a40(self); return *(u64*)&s; }