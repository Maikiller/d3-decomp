extern int * sub_14025ef30(void);
extern int sub_140832c70(void);

unsigned char sub_14025ef50(void)
{
    int *p = sub_14025ef30();
    return p && (p[7] || sub_140832c70());
}
