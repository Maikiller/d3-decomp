void sub_140eb54f0(void *);
void cleanup(void *);

extern "C" void sub_1405d97f0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140eb54f0(p);
}
