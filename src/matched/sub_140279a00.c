extern int sub_140759200(void *);
extern unsigned sub_14075dda0(void *);

unsigned sub_140279a00(char *self)
{
    return sub_140759200(self) == 3 ? sub_14075dda0(self) / 60 : 0;
}
