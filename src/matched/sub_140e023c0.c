void sub_140e02d20(void *);
void cleanup(void *);

extern "C" void sub_140e023c0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140e02d20(p);
}
