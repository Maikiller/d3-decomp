void sub_1406ba060(void *);
void cleanup(void *);

extern "C" void sub_1406ba310(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406ba060(p);
}
