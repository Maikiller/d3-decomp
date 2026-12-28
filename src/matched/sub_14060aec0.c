void sub_14060b020(void *);
void cleanup(void *);

extern "C" void sub_14060aec0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14060b020(p);
}
