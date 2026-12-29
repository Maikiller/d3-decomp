extern int g_141867610;
extern void *(*g_140fc18f0)(int);
extern int (*g_140fc18e8)(int, void *);
void *sub_140112340(void);
void *sub_140eb67f0(void *);
int sub_140eb6880(void) {
    g_140fc18f0(g_141867610);
    return g_140fc18e8(g_141867610, sub_140eb67f0(sub_140112340()));
}
