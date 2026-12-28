struct E { char a[0x24]; char f; char b[0x72 - 0x25]; char g; char c[0x64d8 - 0x73]; };
extern struct E G_141484370[];
int sub_1401d0000(int i) { if (!G_141484370[i].f) return G_141484370[i].g != 0; return 1; }
