struct Tag {};
extern void g_target(void *, void *, Tag);
extern "C" void sub_14083fdc0(void *a, void *b)
{
    g_target(a, b, Tag());
}
