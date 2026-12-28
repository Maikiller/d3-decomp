struct I { char pad[0x64]; int x; char rest[0xe7f0 - 0x68]; };
struct R { char pad[0x140]; struct I *items; };
struct G { char pad[0xb28]; int *q; };
extern struct G *g_1c4cc0;
extern struct R *sub_1401c96b0(void);
char *sub_1401c4cc0(void)
{
    int *q = g_1c4cc0->q;
    if (q) {
        struct I *items = sub_1401c96b0()->items;
        if (items) {
            int sel = -1, i;
            for (i = 0; i < 1; i++) {
                if (q[i] != -1) {
                    sel = i;
                    if (q[1] == 1) break;
                    if (items[q[i]].x != -1) break;
                }
            }
            if (sel != -1) return (char *)&items[q[sel]] + 0x60;
        }
    }
    return 0;
}
