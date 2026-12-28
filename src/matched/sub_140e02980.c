void sub_140e02d20(void *);
void cleanup(void *);

extern "C" void sub_140e02980(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140e02d20(p);
}
