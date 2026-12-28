void sub_140253230(void *);
void cleanup(void *);

extern "C" void sub_140253190(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140253230(p);
}
