void sub_140ed4160(void *);
void cleanup(void *);

extern "C" void sub_140ed4330(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140ed4160(p);
}
