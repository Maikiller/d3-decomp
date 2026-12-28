// flags: /O2 /TP /GS- /EHa
struct M{~M(); M(); char p[0x1f];};
struct N{~N(); char p[0x20];}; struct sub_140dec9e0{ N a; N b; ~sub_140dec9e0(); }; sub_140dec9e0::~sub_140dec9e0(){}
