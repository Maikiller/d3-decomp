void sub_140a618f0(void *);
void cleanup(void *);

extern "C" void sub_140a61ce0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140a618f0(p);
}
