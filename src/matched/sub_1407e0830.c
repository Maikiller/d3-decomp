extern int g_141707b10;
extern char ***(*g_140fc18f0)(int);
void *sub_1401c4770(void *,unsigned short);
int sub_14076e730(void *,unsigned int);
int sub_1407e0830(int id) {
    char *obj = **g_140fc18f0(g_141707b10);
    void *target = sub_1401c4770(**(void ***)(obj+0x198),id);
    return sub_14076e730(target,0xfffff235);
}
