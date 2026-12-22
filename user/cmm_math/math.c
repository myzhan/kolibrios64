/*
 * Author Pavel Iakovlev
*/

#define MEMSIZE 4096*10

// Native port of examples/math.c. Preserve its right-to-left evaluation.
#include "../lib/obj/console.h"
#include "../lib/fs.h"

char buffer[10000];
addr code;
bool invalid;
int depth;

:dword getInteger()
{
	dword i = 0;
	byte z = 0;
	while (DSBYTE[code] == ' ') code++;
	if (DSBYTE[code] == '-')
	{
		z = 0xFF;
		code++;
	}
	if (DSBYTE[code] >= '0') && (DSBYTE[code] <= '9')
	{
		while (DSBYTE[code] >= '0') && (DSBYTE[code] <= '9')
		{
			i *= 10;
			i += DSBYTE[code] - '0';
			code++;
		}

		if (z) return -i;
		return i;
	}
    if (DSBYTE[code]!='(') invalid=true;
    return 0;
}


:dword mathEval(dword i)
{
    if (invalid || ++depth>128) { invalid=true; return 0; }
    while (DSBYTE[code]==' ') code++;
    byte op=DSBYTE[code];
    if (!op || op==10 || op==13 || op==')') return i;
    code++;
    if (op=='(') {
        dword inside=mathEval(getInteger());
        if (invalid || DSBYTE[code]!=')') { invalid=true; return 0; }
        code++;
        return mathEval(inside);
    }
    dword rhs=mathEval(getInteger());
    switch (op) {
        case '+': return i+rhs;
        case '-': return i-rhs;
        case '*': return i*rhs;
        case '/': if (rhs) return i/rhs;
    }
    invalid=true;
    return 0;
}

void evaluate(addr text) {
    code=text;
    invalid=false;
    depth=0;
    dword result=mathEval(getInteger());
    if (invalid || DSBYTE[code]==')') con_printf stdcall ("Invalid expression");
    else con_printf stdcall ("Result: %d",result);
}

void main()
{
    load_dll(libConsole, #con_init, 0);
    con_init stdcall (-1,-1,-1,-1,"Math interpreter");
    con_printf stdcall ("Math interpreter v1.0");
    if (DSBYTE[I_Param]) {
        addr data;
        dword size;
        read_file(I_Param,#data,#size);
        con_printf stdcall ("\r\n");
        if (data) { evaluate(data); free(data); }
        else con_printf stdcall ("Cannot read input file");
        con_exit stdcall (0);
    } else {
        loop() {
            con_printf stdcall ("\r\n\r\n: ");
            if (!con_gets(#buffer,sizeof(buffer)) || buffer[0]==10) break;
            evaluate(#buffer);
        }
        con_exit stdcall (1);
    }
    ExitProcess();
}
