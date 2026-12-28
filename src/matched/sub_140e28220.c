void sub_140e27f20(void *);
void cleanup(void *);

extern "C" void sub_140e28220(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140e27f20(p);
}
