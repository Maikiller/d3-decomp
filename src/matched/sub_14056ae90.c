void sub_14056aeb0(void *);
void cleanup(void *);

extern "C" void sub_14056ae90(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14056aeb0(p);
}
