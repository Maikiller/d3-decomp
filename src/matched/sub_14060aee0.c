void sub_14060b090(void *);
void cleanup(void *);

extern "C" void sub_14060aee0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14060b090(p);
}
