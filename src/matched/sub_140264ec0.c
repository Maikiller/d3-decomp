void sub_140264ab0(void *);
void cleanup(void *);

extern "C" void sub_140264ec0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140264ab0(p);
}
