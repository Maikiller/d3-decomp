extern char g_1415ffd70[];
extern void *sub_140198140(void *);
extern int sub_14041d470(void);
typedef int (*Method)(void *, int);
int sub_14041d760(void) {
    void *p = sub_140198140(g_1415ffd70);
    Method fn = (*(Method **)p)[0x48/8];
    return fn(p, sub_14041d470());
}
