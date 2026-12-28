// sub_140c21940 (31 bytes) EXACT flags: /O2 /TP /GS- /EHa
struct T { int x; ~T(); };
T f(){ T t; return t; }
