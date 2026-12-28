void sub_140e28010(void *);
void cleanup(void *);

extern "C" void sub_140e28240(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140e28010(p);
}
