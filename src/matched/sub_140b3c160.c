struct Tag {};
extern void g_target(void *, void *, Tag);
extern "C" void sub_140b3c160(void *a, void *b)
{
    g_target(a, b, Tag());
}
