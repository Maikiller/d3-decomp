extern int sub_1403c7c40(void *);
extern void *g_14167d948;
extern int sub_140592c00(void *);

int sub_1403c78c0(void *p)
{
    if (sub_1403c7c40(p) && !(*(int *)((char *)g_14167d948 + 0x4c)))
        return sub_140592c00(p);
    return 0;
}
