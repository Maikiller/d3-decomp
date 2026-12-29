extern char *g_1414150b0;
extern void *sub_140c7a290(void *,int,void *,int,int,unsigned char);
void *sub_140c7f430(int n, int flags, void *p) {
    return sub_140c7a290(*(void **)(g_1414150b0 + 0xd8), n, p, 0, flags | 0x10, 1);
}
