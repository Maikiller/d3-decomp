void sub_140372200(void *);
void cleanup(void *);

extern "C" void sub_1403721e0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140372200(p);
}
