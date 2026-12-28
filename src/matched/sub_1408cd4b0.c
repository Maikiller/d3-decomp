extern unsigned g_141707b10;
extern char *(*g_140fc18f0)(unsigned);
extern void *sub_1401757a0(int,int,void *,int);
void *sub_1408cd4b0(void) {
    char *p = g_140fc18f0(g_141707b10);
    if (!*(void * *)(p + 0x20)) *(void * *)(p + 0x20) = sub_1401757a0(0x4020,4,0,1);
    return *(void * *)(p + 0x20);
}
