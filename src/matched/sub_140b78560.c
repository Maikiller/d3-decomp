void sub_140b78170(void *);
void cleanup(void *);

extern "C" void sub_140b78560(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140b78170(p);
}
