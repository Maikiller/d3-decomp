void sub_140114600(void *);
void cleanup(void *);

extern "C" void sub_1407d5520(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140114600(p);
}
