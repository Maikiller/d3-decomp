void sub_140264e30(void *);
void cleanup(void *);

extern "C" void sub_14092c9e0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140264e30(p);
}
