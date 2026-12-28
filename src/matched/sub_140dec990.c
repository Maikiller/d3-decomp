typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
struct sub_14092f430 { char d[0x28]; ~sub_14092f430(); };
struct I : sub_14092f430 {};
struct D : sub_14092f430 { I m; ~D(); };
D::~D() {}
void sub_140dec990(D* p) { p->~D(); }
