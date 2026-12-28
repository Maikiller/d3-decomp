extern "C" void (*g_140fc10b8)(void *);
extern "C" void sub_140ab60b0(void **p) noexcept
{
    if (*p)
        g_140fc10b8(*p);
}
