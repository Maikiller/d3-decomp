typedef struct { void *context, *data; } Args;
extern void *sub_14010e1b0(char *,Args *);
extern void *sub_1401f7cd0(char *,Args *);
extern void *sub_1402c08d0(char *,Args *);
extern void sub_140e00330(void *,void *,void *,void *,void *,void *,void *);
void sub_140e00a00(char *p, void *data, void *context) {
    Args args = {context,data};
    sub_140e00330(*(void **)p, sub_14010e1b0(p + 0x78, &args),
        sub_1402c08d0(p + 0x70, &args), sub_1401f7cd0(p + 0x68, &args),
        sub_14010e1b0(p + 0x60, &args), sub_14010e1b0(p + 0x28, &args),
        sub_14010e1b0(p + 0x8, &args));
}
