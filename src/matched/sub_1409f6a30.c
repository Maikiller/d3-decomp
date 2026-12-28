struct Tag {};
extern void g_target(void *, void *, Tag);
extern "C" void sub_1409f6a30(void *a, void *b)
{
    g_target(a, b, Tag());
}
