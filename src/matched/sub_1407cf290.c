extern int g_141707b10;
extern char ***(*g_140fc18f0)(int);
void *sub_140113ee0(void);
void sub_1401756f0(void *,void *);
void sub_1407cf290(void) {
    char *p = **g_140fc18f0(g_141707b10);
    sub_1401756f0(*(void **)(p+0x188),sub_140113ee0());
    *(void **)(p+0x188) = 0;
}
