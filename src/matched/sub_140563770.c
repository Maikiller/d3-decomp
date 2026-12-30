struct Pair { void *first, *second; };
extern struct Pair *g_1416c9480;
extern char g_141521170[];
extern int g_141426390;
extern struct Pair *sub_140175460(unsigned __int64);
extern char *sub_140198140(void *);
void sub_140563770(void) {
    struct Pair *pair = sub_140175460(0x10);
    g_1416c9480 = pair;
    pair->first = 0;
    pair->second = 0;
    char *target = sub_140198140(g_141521170);
    *(int *)(target+0xc08) = g_141426390;
}
