typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
struct sub_1407f8670 { char d[0x38]; ~sub_1407f8670(); };
struct sub_14020b7b0 { char d; ~sub_14020b7b0(); };
struct J { sub_14020b7b0 i; __forceinline ~J() {} };
struct K { J j; __forceinline ~K() {} };
struct D : sub_1407f8670 { K m; ~D(); };
D::~D() {}
