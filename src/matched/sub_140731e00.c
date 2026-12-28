extern void *g_ctx;
extern void sub_14017de10(void *o, void *ctx, ...);
void sub_140731e00(void *a, void *b, float *v, void *o)
{
    sub_14017de10(o, g_ctx, *v * 3600.0f);
}
