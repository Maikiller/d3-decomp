void sub_140650bb0(void *);
void cleanup(void *);

extern "C" void sub_140650f50(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140650bb0(p);
}
