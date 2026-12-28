void sub_140454ed0(void *);
void cleanup(void *);

extern "C" void sub_140454f90(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140454ed0(p);
}
