// flags: /O2 /TP /GS- /EHa
struct N{~N(); char p[0x20];}; struct M{~M(); char c;}; struct sub_140ed04c0{ N a; M b; ~sub_140ed04c0(); }; sub_140ed04c0::~sub_140ed04c0(){}
