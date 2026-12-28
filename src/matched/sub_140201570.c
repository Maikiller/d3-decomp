extern char *sub_140197c40(void);
extern void *sub_140198190(void *);

void sub_140201570(void)
{
    void *p = sub_140198190(sub_140197c40() + 0x238);
    (*(void (***)(void *, int))p)[9](p, 0);
}
