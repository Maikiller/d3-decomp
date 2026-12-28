void sub_14027ce10(void *);
void cleanup(void *);

extern "C" void sub_14027cdf0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14027ce10(p);
}
