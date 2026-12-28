void sub_14017fc20(void *);
void cleanup(void *);

extern "C" void sub_140193750(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14017fc20(p);
}
