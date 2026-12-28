void sub_140832420(void *);
void cleanup(void *);

extern "C" void sub_140832400(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140832420(p);
}
