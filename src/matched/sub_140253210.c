void sub_1402533f0(void *);
void cleanup(void *);

extern "C" void sub_140253210(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1402533f0(p);
}
