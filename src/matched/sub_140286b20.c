extern void * sub_140197e40(void);
extern void sub_14019bff0(void *, int);
extern void ** sub_14036fb10(void);
extern void * sub_1401ba3b0(void);
extern void sub_1402a86d0(void *);

void sub_140286b20(void)
{
    void *p;
    sub_14019bff0(sub_140197e40(), 1);
    p = sub_14036fb10()[4];
    if (!(*(int (***)(void *))p)[7](p))
        sub_1402a86d0(sub_1401ba3b0());
}
