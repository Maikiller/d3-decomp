void sub_14060afb0(void *);
void cleanup(void *);

extern "C" void sub_14060aea0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14060afb0(p);
}
