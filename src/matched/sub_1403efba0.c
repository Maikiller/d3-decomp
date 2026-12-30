extern char *sub_1401983c0(void *);
extern __int64 g_1413e1fe0;
extern void sub_1401e6ca0(char *, __int64);
typedef void (*Method)(char *, int);
void sub_1403efba0(void *p) {
    char *obj = sub_1401983c0(p);
    *(__int64 *)(obj + 0x4c4) = g_1413e1fe0;
    sub_1401e6ca0(obj, -1);
    (*(Method *)(*(char **)obj + 0x48))(obj, 0);
}
