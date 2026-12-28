void sub_14092f430(void *);
void cleanup(void *);

extern "C" void sub_140df4560(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14092f430(p);
}
