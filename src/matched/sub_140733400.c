extern "C" void *sub_140780fd0(int);
extern "C" char *sub_140ebdd30(void *);
extern "C" void sub_14017dbf0(void *, const char *);
#pragma code_seg(".x")
static __forceinline const char *name(int id)
{
    if (id != -1) return sub_140ebdd30(sub_140780fd0(id));
    return "x";
}
#pragma code_seg()
extern "C" void sub_140733400(void *a, void *b, int *c, void *out)
{
    sub_14017dbf0(out, name(*c));
}
