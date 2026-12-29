extern void *g_1413e03f0;
extern void sub_1401895e0(void *, void *, void *, int, void *, int);
char *sub_1401893f0(char *p, void *name, int offset, void *data, void *extra)
{
    sub_1401895e0(p,name,g_1413e03f0,offset,data,1);
    *(void **)(p+0x58) = extra;
    return p;
}
