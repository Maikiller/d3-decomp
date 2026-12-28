void sub_140452dc0(void *);
void cleanup(void *);

extern "C" void sub_140452ed0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140452dc0(p);
}
