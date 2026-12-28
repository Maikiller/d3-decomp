struct Panel { void *table; char pad[0xa00]; ~Panel() noexcept(false); };
extern "C" char g_140fd2430;
extern "C" void sub_14017db80(void *);
extern "C" void sub_140c71878(void *, int, int, void (*)(void *));

Panel::~Panel() noexcept(false)
{
    sub_14017db80((char *)this + 0xa08);
    table = &g_140fd2430;
    sub_140c71878((char *)this + 0x478, 24, 2, sub_14017db80);
}
