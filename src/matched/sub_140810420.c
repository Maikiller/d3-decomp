struct sub_140af5fe0 { virtual ~sub_140af5fe0(); };
struct sub_140af6cf0 { char d[0x10]; ~sub_140af6cf0(); };
struct sub_14056ae80 { char d[0x18]; ~sub_14056ae80(); };
struct sub_140810420x : sub_140af5fe0 { sub_140af6cf0 u; sub_14056ae80 a, b; char pad[0x10]; sub_14056ae80 c; void sub_1408285f0(); virtual ~sub_140810420x(); };
sub_140810420x::~sub_140810420x() { sub_1408285f0(); }
