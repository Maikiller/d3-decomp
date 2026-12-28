void sub_1408432a0(void *);
void cleanup(void *);

extern "C" void sub_140441280(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1408432a0(p);
}
