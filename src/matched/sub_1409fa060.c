#include <string.h>
typedef unsigned long long u64; typedef unsigned u32; typedef unsigned char u8; typedef long long i64;
struct N{u64 next;}; struct S{const char* p; u64 n; bool match(const S& o)const;};
#pragma code_seg(".aux")
static __forceinline int lo(char c){ return (unsigned char)(c-'A')<=25 ? c+32 : c; } static __forceinline int lo2(int c){ return (unsigned char)(c-'A')<=25 ? c+32 : c; }
#pragma code_seg()
bool S::match(const S& o)const{ u64 len=n; if(o.n<len) return false; for(u64 i=0;i<len;++i){ int c=p[i]; if(c=='*') return true; if(lo(c)!=lo(o.p[i])) return false; } return true; }