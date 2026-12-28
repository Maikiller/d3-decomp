typedef struct Context Context;
struct Context { int (**table)(Context *); };
extern void *sub_1405db520(void);
extern Context *sub_140116000(void *);
extern void sub_140623d40(Context *, int);
void sub_1406cf380(char *p)
{
    Context *ctx = sub_140116000(sub_1405db520());
    if (ctx->table[4](ctx))
        sub_140623d40(ctx, *(int *)(p + 0x20));
}
