void sub_14051b710(void *);
void cleanup(void *);

extern "C" void sub_14051b6f0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14051b710(p);
}
