// Keep the application entry callable from runtime.c. Fasm2 reserves
// the names of several of the upstream global arrays.
extern "C" int t2_convert();
#define main t2_convert
#define word t2_word
#define str t2_str
#define segment t2_segment
