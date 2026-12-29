typedef void (*Method)(void *, int);
extern char g_14162e630, g_1415e6b48;
extern void *g_1415e6b40;
extern int g_1413eea0c, g_1413eea08;
extern int sub_14019cd20(void *), sub_140701fe0(int);
extern Method **sub_1401983c0(void *);
extern void sub_1401ba4e0(void *, void *, void *), sub_1402635f0(void), sub_140263180(void);
void sub_140262c30(void) {
    Method **obj;
    if (sub_14019cd20(&g_14162e630)) {
        obj = sub_1401983c0(&g_14162e630);
        (*obj)[9](obj, 0);
    }
    sub_1401ba4e0(&g_14162e630, g_1415e6b40, &g_1415e6b48);
    obj = sub_1401983c0(&g_14162e630);
    (*obj)[9](obj, 1);
    sub_1402635f0();
    g_1413eea0c = sub_140701fe0(0x77f);
    g_1413eea08 = sub_140701fe0(0x32f);
    sub_140263180();
}
