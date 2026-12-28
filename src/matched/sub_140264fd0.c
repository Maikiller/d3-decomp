extern int sub_140120230(char *);
extern void sub_140175470(char *);

void sub_140264fd0(char **self)
{
    if (self[1] && !sub_140120230(self[1] + 16)) {
        char *p = self[1];
        (*(void (**)(char *))(p + 8))(p + 24);
        sub_140175470(p);
        self[1] = 0;
    }
}
