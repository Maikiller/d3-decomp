struct O { virtual ~O(); char pad[0x40]; char flag; };
#pragma code_seg(".x")
struct M { char pad[0x50]; __forceinline ~M() { O *o = (O*)this; if (o->flag) o->~O(); } };
#pragma code_seg()
struct sub_140650dd0 { M m; ~sub_140650dd0(); };
sub_140650dd0::~sub_140650dd0() {}
