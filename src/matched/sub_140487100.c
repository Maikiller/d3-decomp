extern int *g_1416c5ce0;
extern void sub_140316230(void *);
extern void sub_1402d6840(int);
void sub_140487100(void *p) {
    if (g_1416c5ce0 && !*g_1416c5ce0) {
        sub_140316230(p);
        sub_1402d6840(0);
    }
}
