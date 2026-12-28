void sub_140aa72b0(void *);
void cleanup(void *);

extern "C" void sub_140aa70b0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140aa72b0(p);
}
