struct P { char p[0x478]; int v; };
P *sub_140509ee0(void *);
int sub_140509c80(char *a)
{
    if (*(int *)(a + 0x113c)) return *(int *)(a + 0x1148);
    if (*(unsigned *)(a + 0x115c) > 0) { int &r = sub_140509ee0(a)->v; return *(int *)(a + 0x1168) + r; }
    return sub_140509ee0(a)->v;
}
