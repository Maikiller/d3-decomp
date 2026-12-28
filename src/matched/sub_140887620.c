// flags: /O2 /TP /GS-
struct X{char p[7]; unsigned char f;}; extern "C" bool gb; extern "C" X* g();
extern "C" bool sub_140887620(){ return gb || (g()->f&4); }
