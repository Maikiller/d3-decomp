// sub_1403de770 (31 bytes) flags: /O2 /GS- /TP
struct G { char p[0x1874]; int x; };
extern G* gp;
void sub_1403de610();
void sub_1403ddc10(int);
void f(){ sub_1403de610(); sub_1403ddc10(gp->x); }
