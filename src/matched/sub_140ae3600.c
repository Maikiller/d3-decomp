struct Tag {};
extern void g_target(void *, void *, Tag);
extern "C" void sub_140ae3600(void *a, void *b)
{
    g_target(a, b, Tag());
}
