extern char *g_1416f5250;
void sub_140eaa870(void *,int);
void sub_1401756f0(void *,int);
void sub_1404fd570(void) {
    void **p = (void **)(g_1416f5250+0xab0);
    sub_140eaa870(*(void **)*p,0);
    sub_1401756f0(*p,0);
    *p = 0;
}
