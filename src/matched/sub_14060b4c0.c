void sub_14060b2a0(void *);
void cleanup(void *);

extern "C" void sub_14060b4c0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14060b2a0(p);
}
