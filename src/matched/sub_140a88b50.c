struct Tag {};
extern void g_target(void *, void *, Tag);
extern "C" void sub_140a88b50(void *a, void *b)
{
    g_target(a, b, Tag());
}
