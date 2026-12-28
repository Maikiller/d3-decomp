void sub_140650a80(void *);
void cleanup(void *);

extern "C" void sub_140650f90(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140650a80(p);
}
