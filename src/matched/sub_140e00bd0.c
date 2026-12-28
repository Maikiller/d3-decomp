struct Args { void *value; };
extern void *sub_14010e1b0(char *,struct Args *);
extern void sub_140dfc0d0(void *,void *,void *,void *,void *,void *);
void sub_140e00bd0(char *p) {
    struct Args args;
    sub_140dfc0d0(*(void * *)(p),sub_14010e1b0(p + 0x98,&args),sub_14010e1b0(p + 0x68,&args),
        sub_14010e1b0(p + 0x40,&args),sub_14010e1b0(p + 0x28,&args),sub_14010e1b0(p + 0x8,&args));
}
