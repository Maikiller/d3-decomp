extern int g_141707b10;
extern char ***(*g_140fc18f0)(int);
int sub_1401c4ca0(void);
void *sub_1401c4770(void *,unsigned short);
int sub_14041f180(void *);
int sub_14041ace0(void) {
    int id = sub_1401c4ca0();
    char *obj = **g_140fc18f0(g_141707b10);
    return sub_14041f180(sub_1401c4770(**(void ***)(obj+0x198),id));
}
