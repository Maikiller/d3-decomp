typedef struct { void *context, *data; } Args;
extern void *sub_14010e1b0(char *,Args *);
extern void *sub_1401f7cd0(char *,Args *);
extern void *sub_1402c08d0(char *,Args *);
extern void sub_140df9030(void *,void *,void *,void *,void *,void *,void *);
void sub_140df9090(char *p, void *data, void *context) {
    Args args = {context,data};
    sub_140df9030(*(void **)p, sub_14010e1b0(p + 0x90, &args),
        sub_1402c08d0(p + 0x88, &args), sub_1401f7cd0(p + 0x80, &args),
        sub_14010e1b0(p + 0x60, &args), sub_14010e1b0(p + 0x28, &args),
        sub_14010e1b0(p + 0x8, &args));
}
