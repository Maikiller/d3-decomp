typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
#pragma code_seg(".aux")
struct V{ virtual ~V(); }; struct P{ V*p; __forceinline ~P(){ if(p) delete p; } }; struct H{ P x; ~H(); };
#pragma code_seg()
H::~H(){}
