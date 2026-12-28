extern int g_flag;
extern void *g_obj;
void *F1(void *o);
void F2(void *h, void **b, int *a);
void F3(void *h, int z, int a);
void F4(void *o, void *h);
void sub_14058fa90(void)
{
    if (g_flag == 1) {
        void *h = F1(g_obj);
        if (h) {
            int a;
            void *b;
            F2(h, &b, &a);
            F3(h, 0, a);
            F4(g_obj, h);
        }
    }
}
