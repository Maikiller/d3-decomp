void sub_1406f5ff0(void *);
void cleanup(void *);

extern "C" void sub_1406f5fd0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406f5ff0(p);
}
