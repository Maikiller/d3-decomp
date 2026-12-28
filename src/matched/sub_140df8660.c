struct Args { void *value; };
extern void *sub_14010e1b0(char *,struct Args *);
extern void sub_140df8560(void *,void *,void *,void *,void *,void *);
void sub_140df8660(char *p) {
    struct Args args;
    sub_140df8560(*(void * *)(p),sub_14010e1b0(p + 0x70,&args),sub_14010e1b0(p + 0x48,&args),
        sub_14010e1b0(p + 0x30,&args),sub_14010e1b0(p + 0x28,&args),sub_14010e1b0(p + 0x8,&args));
}
