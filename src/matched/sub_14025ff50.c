extern char * sub_14025ef30(void);
extern void sub_140257130(char *, unsigned *);

void sub_14025ff50(char *self)
{
    unsigned key = (*(unsigned *)(self + 4) << 8) | *(unsigned char *)self;
    sub_140257130(sub_14025ef30() + 24, &key);
}
