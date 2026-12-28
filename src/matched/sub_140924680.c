void sub_140924560(void *);
void cleanup(void *);

extern "C" void sub_140924680(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140924560(p);
}
