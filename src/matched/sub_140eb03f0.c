// flags: /O2 /GS- /TP /EHa
struct B{ __declspec(dllimport) ~B(); char c[0x40]; }; struct M{ __declspec(dllimport) ~M(); char c; }; struct K140eb03f0: B { M m; ~K140eb03f0(); };
K140eb03f0::~K140eb03f0(){}
