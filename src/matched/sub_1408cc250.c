extern int g_141707b10;
extern void *** (*g_140fc18f0)(int);
void sub_140173530(void *);
void * sub_140113ee0(void);
void sub_1401756f0(void *, void *);
void sub_1408cc250(void) {
    void *p = **g_140fc18f0(g_141707b10);
    sub_140173530(*(void **)((char *)p + 0x160));
    sub_1401756f0(*(void **)((char *)p + 0x160), sub_140113ee0());
    *(void **)((char *)p + 0x160) = 0;
}
