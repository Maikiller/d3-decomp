void sub_1408d4600(void *);
void cleanup(void *);

extern "C" void sub_1408d46d0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1408d4600(p);
}
