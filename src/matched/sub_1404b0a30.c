extern int g_1413efe10,g_1413efe14;
extern char *g_1416f5250;
char *sub_1401ba7f0(void *,int);
void sub_1404b0a30(int id,char *p) {
    void *base = *(void **)(g_1416f5250+0xa20);
    id = id == g_1413efe10 ? g_1413efe14 : id;
    *(int *)(sub_1401ba7f0(base,(unsigned short)id)+0x1e8) = *(int *)(p+0x158);
}
