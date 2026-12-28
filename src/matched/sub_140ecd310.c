void sub_140ecd040(void *);
void cleanup(void *);

extern "C" void sub_140ecd310(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140ecd040(p);
}
