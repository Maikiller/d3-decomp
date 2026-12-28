void sub_140eb0270(void *);
void cleanup(void *);

extern "C" void sub_140eb0250(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140eb0270(p);
}
