void sub_14060b100(void *);
void cleanup(void *);

extern "C" void sub_14060af00(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14060b100(p);
}
