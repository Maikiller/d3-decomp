void sub_14035b090(void *);
void cleanup(void *);

extern "C" void sub_14035b070(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14035b090(p);
}
