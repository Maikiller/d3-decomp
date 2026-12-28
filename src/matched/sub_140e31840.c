void sub_1401469c0(void *);
void cleanup(void *);

extern "C" void sub_140e31840(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1401469c0(p);
}
