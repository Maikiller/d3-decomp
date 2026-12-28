int sub_1403b78c0(void);int sub_140701fe0(int);void sub_1404ab8e0(int,int,int,int,int);
struct R { char pad[0x1dc]; int v; }; struct M { R *sub_1401ba7f0(unsigned short); R *f(int id){ return sub_1401ba7f0((unsigned short)id);} }; extern int g_fe10, g_fe14;
struct G { char pad[0xa20]; M *p; M *get(){return p;} }; extern G *g_5250; inline M *gm(){ return g_5250->p; }

void sub_1403b0d10(void){ int id = sub_1403b78c0(); if (id != -1) { sub_1404ab8e0(sub_140701fe0(0x1d2), id, 0, 0, 0); M *m = gm(); if (id == g_fe10) id = g_fe14; m->f(id)->v = 0; } }
