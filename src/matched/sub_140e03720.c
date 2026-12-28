void sub_140e02060(void *);
void cleanup(void *);

extern "C" void sub_140e03720(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140e02060(p);
}
