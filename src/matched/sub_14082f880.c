#include <string.h>
#include <utility>
#include <algorithm>
typedef unsigned long long u64; typedef unsigned u32; typedef long long i64;
#pragma code_seg(".aux")
struct V{const char* p; const char* e;}; struct G{V v; V* o; __forceinline G(V* s):v(*s),o(s){} __forceinline ~G(){*o=v;}}; static __forceinline bool ws(int c){ return c==' '||c=='\t'||c=='\n'||c=='\r';}
#pragma code_seg()
void f(V* s){ G g(s); while(ws(*g.v.p)) ++g.v.p; }