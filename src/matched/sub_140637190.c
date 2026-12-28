void sub_140788510(void *);
void cleanup(void *);

extern "C" void sub_140637190(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140788510(p);
}
