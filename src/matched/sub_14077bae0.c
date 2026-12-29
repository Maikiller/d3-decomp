extern "C" void *sub_14077d270(void *);
extern "C" void sub_14077bac0(void *, int, float);
static __forceinline void apply(void *o, int i, float v) { sub_14077bac0(o, i, v); }
extern "C" void sub_14077bae0(void *p, int i, float v)
{
    apply(sub_14077d270(p), i, v);
}
