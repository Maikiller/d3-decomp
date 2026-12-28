void sub_140aa71a0(void *);
void cleanup(void *);

extern "C" void sub_140aa7070(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140aa71a0(p);
}
