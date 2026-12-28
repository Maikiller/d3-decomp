void sub_1409a84b0(void *);
void cleanup(void *);

extern "C" void sub_140e28190(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1409a84b0(p);
}
