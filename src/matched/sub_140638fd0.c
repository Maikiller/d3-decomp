void sub_140788510(void *);
void cleanup(void *);

extern "C" void sub_140638fd0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140788510(p);
}
