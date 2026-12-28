// flags: /O2 /GS- /TP
extern "C" {
__declspec(dllimport) char*** c1(int); extern int g; float sub_1406ecf10(){ return 1.0f / *(float*)(**c1(g)+0x24); }
}
