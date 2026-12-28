void sub_1408b95f0(void *);
void cleanup(void *);

extern "C" void sub_14056ae60(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1408b95f0(p);
}
