void sub_140e021a0(void *);
void cleanup(void *);

extern "C" void sub_140e03760(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140e021a0(p);
}
