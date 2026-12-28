void sub_140930960(void *);
void cleanup(void *);

extern "C" void sub_140603be0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140930960(p);
}
