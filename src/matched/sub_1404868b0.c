extern int sub_14019cd20(void *);
extern void *g_1416c5ce0;
extern void *sub_140485110(void);
extern void sub_140485790(void *, void *, int);
static __forceinline void dispatch(void *result, void *p) {
    sub_140485790(p, result, 0);
}
void sub_1404868b0(void *p) {
    if (sub_14019cd20(p) && g_1416c5ce0)
        dispatch(sub_140485110(), p);
}
