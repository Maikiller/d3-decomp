void sub_140ed0370(void *);
void cleanup(void *);

extern "C" void sub_140ed0480(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140ed0370(p);
}
