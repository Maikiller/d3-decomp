extern void ** sub_14029bf80(void);
extern char g_1402a1f30;
extern char g_1402a4360;

void *** sub_14029b970(void ***self)
{
    *self = sub_14029bf80();
    (*self)[0] = &g_1402a1f30;
    (*self)[1] = &g_1402a4360;
    return self;
}
