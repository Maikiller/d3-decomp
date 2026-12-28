void sub_14060af40(void *);
void cleanup(void *);

extern "C" void sub_14060ae80(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14060af40(p);
}
