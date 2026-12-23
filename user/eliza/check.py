"""Exercise ELIZA's real input loop with a host console adapter."""
import subprocess
import tempfile
from pathlib import Path

here = Path(__file__).resolve().parent
with tempfile.TemporaryDirectory() as tmp:
    shim = Path(tmp)/'console.c'
    shim.write_text("""
#include <stdio.h>
extern int tool_main(const char *);
long read_key(char *c) { return fread(c,1,1,stdin); }
long console_out(const char *s,unsigned long n) { return fwrite(s,1,n,stdout); }
int main(int argc,char **argv) { return tool_main(argv[1]); }
""")
    exe = Path(tmp)/'check'
    subprocess.run(['clang','-O2',here/'eliza.c',shim,'-o',exe],check=True)
    def chat(*args, text=''):
        return subprocess.check_output([exe,*args],input=text,text=True)
    assert chat('hello') == 'HOW DO YOU DO--PLEASE STATE YOUR PROBLEM.\n'
    assert chat("can you help your dog") == "DON'T YOU BELIEVE THAT I CAN  HELP MY DOG\n"
    assert chat("I am sure you were here") == "DID YOU COME TO ME BECAUSE YOU ARE  SURE I WAS HERE\n"
    assert chat("I feel tired") == 'TELL ME MORE ABOUT SUCH FEELINGS.\n'
    conversation = chat(text="hellp\bo\nwhy\nxyz\nbye\nhello\n")
    assert conversation.endswith("HOW DO YOU DO--PLEASE STATE YOUR PROBLEM.\n"
                                 "> why\nDOES THAT QUESTION INTEREST YOU?\n"
                                 "> xyz\nI SEE.\n"
                                 "> bye\nThanks for talking things over with Eliza, bye\n")
    assert chat(text='xyz\n'*11).count('SAY, DO YOU HAVE ANY PSYCHOLOGICAL PROBLEMS?') == 2
    print('ELIZA conversation, input editing, reflection, paging and exit passed')
