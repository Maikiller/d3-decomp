extern char g_141465ef0[];
extern void (*g_141466180)(void);
void sub_140110950(void *, void *, int);
void sub_140129ce0(void);
void sub_140127f80(void);

void sub_140127fb0(void *src) {
    sub_140110950(g_141465ef0, src, 0x290);
    g_141466180 = sub_140129ce0;
    sub_140127f80();
}
