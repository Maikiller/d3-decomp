void sub_140ed41e0(void *);
void cleanup(void *);

extern "C" void sub_140ed4350(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140ed41e0(p);
}
