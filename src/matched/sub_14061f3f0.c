struct R { char p[0x430]; void* q; }; R* sub_1405db520(); void* sub_140608970(void*); bool sub_140e06b90(void*); bool sub_1406e9e10(void*);
static __forceinline bool g(char* o){ return sub_140e06b90(sub_140608970(sub_1405db520()->q)) && !sub_1406e9e10(o+0x7dc); }
int sub_14061f3f0(char* o){ if(g(o)) return 1; return 0; }
