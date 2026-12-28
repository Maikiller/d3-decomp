// flags: /O2 /TP /GS- /EHa
struct N{~N(); char p[0x30];}; struct M{~M(); char c;}; struct sub_1404f1250{ N a; M b; ~sub_1404f1250(); }; sub_1404f1250::~sub_1404f1250(){}
