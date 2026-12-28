void sub_1409a84b0(void *);
void cleanup(void *);

extern "C" void sub_140e281b0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1409a84b0(p);
}
