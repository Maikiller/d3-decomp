void sub_140430d80(void *);
void cleanup(void *);

extern "C" void sub_14056af20(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140430d80(p);
}
