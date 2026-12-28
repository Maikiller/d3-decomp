extern char g_1414d8c60, g_1413e1fe0;
extern void *sub_140197e70(void *);
extern void sub_140519050(void *, int);
extern void sub_140518fd0(void *, int);
extern void sub_14022a7e0(void *, void *);
extern void sub_140518d00(void *, int);

void sub_1403f43f0(void) {
    void *p = sub_140197e70(&g_1414d8c60);
    sub_140519050(p, -1);
    sub_140518fd0(p, -1);
    sub_14022a7e0(p, &g_1413e1fe0);
    sub_140518d00(p, -1);
}
