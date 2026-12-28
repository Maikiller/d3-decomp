void sub_140dec910(void *);
void cleanup(void *);

extern "C" void sub_140ed04a0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140dec910(p);
}
