void sub_140172e50(void *);
void cleanup(void *);

extern "C" void sub_140172e10(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140172e50(p);
}
