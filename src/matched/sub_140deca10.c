// flags: /O2 /TP /GS- /EHa
struct N{~N(); char p[0x20];}; struct M{~M(); char c;}; struct sub_140deca10{ N a; M b; ~sub_140deca10(); }; sub_140deca10::~sub_140deca10(){}
