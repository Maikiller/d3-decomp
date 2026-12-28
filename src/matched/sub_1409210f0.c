void sub_140920a60(void *);
void cleanup(void *);

extern "C" void sub_1409210f0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140920a60(p);
}
