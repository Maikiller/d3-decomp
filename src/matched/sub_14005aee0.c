extern __declspec(thread) char g_14181dd00[56];
extern void g_140fbb280(void);
extern void sub_140c71e2c(void (*)(void));

void sub_14005aee0(void)
{
    char *s = g_14181dd00 + 16;
    *(unsigned __int64 *)(s + 16) = 0x800000000000000full;
    *(char **)s = s + 24;
    *(__int64 *)(s + 8) = 0;
    s[24] = 0;
    sub_140c71e2c(g_140fbb280);
}
