void sub_140264c40(void *);
void cleanup(void *);

extern "C" void sub_140264f00(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140264c40(p);
}
