typedef void (*Mgr)(void*, void*, int);
struct D { void* a; Mgr* m; char s[0x10]; ~D() { (*m)(s, 0, 0); } };
struct sub_14056ae80 { ~sub_14056ae80(); char p[0x18]; };
struct sub_1409356b0 { ~sub_1409356b0(); char p[0x28]; };
struct sub_14095a2d0 { ~sub_14095a2d0(); char p[8]; };
struct I { D d; sub_14056ae80 x; sub_1409356b0 y; sub_14095a2d0 z; };
struct sub_140e01d10 { void* h; I in; ~sub_140e01d10(); };
sub_140e01d10::~sub_140e01d10() {}
