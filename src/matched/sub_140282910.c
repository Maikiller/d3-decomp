extern char sub_140286b20[], sub_140286b60[];
void sub_140287760(void *, void *);
void sub_14027f2f0(void);
void *sub_14036fb10(void);
void sub_140432d70(void);
void sub_140282910(void) {
    sub_140287760(sub_140286b20, sub_140286b60);
    sub_14027f2f0();
    void *ctx = sub_14036fb10();
    void *obj = *(void * *)((char *)ctx + 0x20);
    if (!(*(int (***)(void *))obj)[7](obj)) sub_140432d70();
}
