void sub_140b2b6b0(void *);
void cleanup(void *);

extern "C" void sub_140b2b630(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140b2b6b0(p);
}
