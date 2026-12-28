extern void ** sub_1401ba3b0(void);
extern int sub_14019cd20(void **);
extern unsigned char * sub_1401983c0(void **);
extern void * g_14162e630;

int sub_140262db0(void)
{
    if (*sub_1401ba3b0() != g_14162e630 && sub_14019cd20(&g_14162e630))
        return (sub_1401983c0(&g_14162e630)[24] >> 2) & 1;
    return 0;
}
