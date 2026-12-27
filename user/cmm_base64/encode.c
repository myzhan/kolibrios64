/* Build with CMM and PaulCodeman's original lib/base64.h in this directory.
   The argument is the complete input path. Output is a new .b64 sibling. */
#include "../lib/obj/console.h"
#include "../lib/fs.h"
#include "base64.h"

byte block[3072];
char bufferb64[4097];
char destination[4096];

int encode(char *path)
{
    CmmFileInfo info;
    dword offset=0, count;
    IF (GetFileInfo(path,#info)) || (info.attributes & 0x18) {
        con_write_asciiz("Cannot open input\r\n");
        RETURN 1;
    }
    IF (info.size>3221225469ULL) || (strlen(path)+5>sizeof(destination)) {
        con_write_asciiz("Input or path too large\r\n");
        RETURN 1;
    }
    strcpy(#destination,path);
    strcat(#destination,".b64");
    // Stage the entire result on FAT32 and publish only on success.
    // Begin with create-only set so an existing file cannot be replaced.
    IF (cmm_call(11,6,#destination,1,0)) {
        con_write_asciiz("Cannot start output\r\n");
        RETURN 1;
    }
    WHILE (offset<info.size) {
        count=info.size-offset;
        IF (count>sizeof(block)) count=sizeof(block);
        IF (ReadFile(offset,count,#block,path)) goto failed;
        // Only the last block can have fewer than a multiple of three bytes.
        base64_encode(#block,#bufferb64,count);
        IF (cmm_call(11,7,#bufferb64,((count+2)/3)*4,0)) goto failed;
        offset+=count;
    }
    IF (cmm_call(11,8,0,0,0)) goto failed;
    con_write_asciiz("Created ");
    con_write_asciiz(destination);
    con_write_asciiz("\r\n");
    RETURN 0;
failed:
    cmm_call(11,9,0,0,0);
    con_write_asciiz("Read failed or output unavailable\r\n");
    RETURN 1;
}

void main(char *args)
{
    int status=0;
    con_init stdcall (-1,-1,-1,-1,"Base64 encoder");
    IF (*args) status=encode(args);
    ELSE {
        base64_encode("Kevin van Zonneveld",#bufferb64,19);
        con_write_asciiz(bufferb64);
        con_write_asciiz("\r\nPass an input path to create a .b64 file.\r\n");
    }
    con_exit stdcall (0);
    exit(status);
}
