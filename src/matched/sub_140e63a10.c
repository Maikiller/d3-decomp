extern void (*g_140fc1798)(unsigned *);
extern float g_14185f498;

float sub_140e63a10(unsigned *start)
{
    unsigned now;
    g_140fc1798(&now);
    return (int)(now - *start) * g_14185f498;
}
