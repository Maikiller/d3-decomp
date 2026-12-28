void sub_14060b170(void *);
void cleanup(void *);

extern "C" void sub_14060af20(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14060b170(p);
}
