struct sub_140af5fe0 { virtual ~sub_140af5fe0(); };
struct sub_140af6cf0 { char d[0xb0]; ~sub_140af6cf0(); };
struct sub_14071ec60 { ~sub_14071ec60(); char d[0x18]; };
struct sub_14056ae80 { char d[0x18]; ~sub_14056ae80(); };
struct sub_140851b70x : sub_140af5fe0 { sub_140af6cf0 u; sub_14071ec60 a; char pad[0x18]; sub_14056ae80 b; sub_14071ec60 c, e; void sub_14085eba0(); virtual ~sub_140851b70x(); };
sub_140851b70x::~sub_140851b70x() { sub_14085eba0(); }
