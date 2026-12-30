extern void *g_1413fc260;
void sub_1401895e0(void *,void *,void *,int,void *,int);
char *sub_140734120(char *p,void *q,int a,int b,int x,int y) {
    sub_1401895e0(p,q,g_1413fc260,a,0,b);
    *(int *)(p+0x40) = x;
    *(int *)(p+0x54) = y;
    return p;
}
