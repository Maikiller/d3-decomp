struct Args { void *value; int *index; };
extern void *sub_1401f7cd0(char *,struct Args *), *sub_1402c08d0(char *,struct Args *), *sub_14010e1b0(char *,struct Args *);
extern void sub_1405f9ae0(char *,void *,void *,void *);
void sub_1405f99c0(char *p,int i,void *v) {
    struct Args args = {v,&i};
    sub_1405f9ae0(p,sub_14010e1b0(p + 0x10,&args),sub_1402c08d0(p + 0x9,&args),sub_1401f7cd0(p + 0x8,&args));
}
