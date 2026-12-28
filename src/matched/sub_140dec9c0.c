void sub_140950230(void *);
void cleanup(void *);

extern "C" void sub_140dec9c0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140950230(p);
}
