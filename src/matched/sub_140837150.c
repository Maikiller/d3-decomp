extern unsigned g_141707b10;
extern char *(*g_140fc18f0)(unsigned);
extern void *sub_1401757a0(int,int,void *,int);
void *sub_140837150(void) {
    char *p = g_140fc18f0(g_141707b10);
    if (!*(void * *)(p + 0x28)) *(void * *)(p + 0x28) = sub_1401757a0(0xac800,4,0,1);
    return *(void * *)(p + 0x28);
}
