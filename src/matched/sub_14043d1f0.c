// flags: /O2 /TP /GS- /EHa
struct M{~M(); M(); char p[0x1f];};
struct N{~N(); char p[0x20];}; struct sub_14043d1f0{ N a; N b; ~sub_14043d1f0(); }; sub_14043d1f0::~sub_14043d1f0(){}
