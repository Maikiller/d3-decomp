extern char g_141545f50;
extern char *g_14166f080;
int sub_14019cd20(void *);
char *sub_140197fe0(void *);
void sub_1401e8b80(void *, int, float);
void sub_140339c20(void)
{
    if (sub_14019cd20(&g_141545f50)) {
        char *p = sub_140197fe0(&g_141545f50);
        if (!*(int *)(p + 0x480)) {
            sub_1401e8b80(p, 0, 0.0f);
            *(int *)(g_14166f080 + 0x4) = 1;
        }
    }
}
