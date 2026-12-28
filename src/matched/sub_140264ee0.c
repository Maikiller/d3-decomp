void sub_140264b60(void *);
void cleanup(void *);

extern "C" void sub_140264ee0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140264b60(p);
}
