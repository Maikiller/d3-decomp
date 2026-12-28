void sub_1406ba100(void *);
void cleanup(void *);

extern "C" void sub_1406ba330(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406ba100(p);
}
