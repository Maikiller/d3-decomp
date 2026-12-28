void sub_14014cc10(void);
void cleanup(void *);

extern "C" void sub_140147bf0(void *p) noexcept
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14014cc10();
}
