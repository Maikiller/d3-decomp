extern void sub_140120350(char *);
extern void sub_140120390(char *);
extern void sub_14024fc10(int);
extern char g_141628328;

void sub_140251cc0(char *self)
{
    *(int *)(self + 8) = 1;
    sub_140120350(self);
    sub_140120390(&g_141628328);
    sub_14024fc10(0);
}
