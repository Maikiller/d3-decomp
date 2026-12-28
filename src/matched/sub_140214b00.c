extern char g_1415ece40;
extern int sub_14019cd20(void *);
extern unsigned char *sub_140197c70(void *);

int sub_140214b00(void)
{
    if (!sub_14019cd20(&g_1415ece40)) return 0;
    return (sub_140197c70(&g_1415ece40)[24] >> 2) & 1;
}
