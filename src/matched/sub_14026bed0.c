extern void sub_14026adf0(char *, char *, unsigned char);
extern __int64 g_14162e880;
extern char * g_14162e878;

void sub_14026bed0(void *a, unsigned char flag)
{
    sub_14026adf0(g_14162e878, g_14162e878 + g_14162e880 * 0x238, flag);
    g_14162e880 = 0;
}
