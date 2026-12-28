void sub_140861590(void *);
void cleanup(void *);

extern "C" void sub_1405f9f30(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140861590(p);
}
