void sub_140172ec0(void *);
void cleanup(void *);

extern "C" void sub_140172e30(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140172ec0(p);
}
