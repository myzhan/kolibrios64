/* Run with a writable output path. Exercise the installed libz or a
   freshly built archive using the same KTCC translation unit. */
#include <stdio.h>
#include <string.h>
#include <zlib.h>

#define REQUIRE(expr) do { if (!(expr)) { printf("libz failed at %d\n",__LINE__); return 1; } } while (0)

static unsigned char plain[131073], packed[140000], restored[sizeof plain];

int main(int argc, char **argv) {
    if (argc != 2) return 2;
    REQUIRE(!strcmp(zlibVersion(), ZLIB_VERSION));
    REQUIRE(sizeof(z_off_t)==8 && sizeof(uLong)==8 && sizeof(z_crc_t)==4);
    for (size_t i=0; i<sizeof plain; ++i) plain[i]=(i*13+(i>>8))&255;
    uLong bytes=sizeof packed, used=sizeof restored;
    REQUIRE(compressBound(sizeof plain)<=bytes);
    REQUIRE(compress2(packed,&bytes,plain,sizeof plain,9)==Z_OK);
    REQUIRE(uncompress(restored,&used,packed,bytes)==Z_OK);
    REQUIRE(used==sizeof plain && !memcmp(restored,plain,used));
    packed[bytes-1]^=1;
    REQUIRE(uncompress(restored,&used,packed,bytes)==Z_DATA_ERROR);
    REQUIRE(crc32(0,(const Bytef *)"123456789",9)==0xcbf43926UL);
    REQUIRE(adler32(1,(const Bytef *)"123456789",9)==0x091e01deUL);

    gzFile out=gzopen(argv[1],"wb6");
    REQUIRE(out && gzbuffer(out,1024)==0);
    REQUIRE(gzprintf(out,"%s %d\n","K64",64)==7);
    REQUIRE(gzprintf(out,"%2048d",1)==0);
    REQUIRE(gzwrite(out,plain,65536)==65536);
    REQUIRE(gzflush(out,Z_SYNC_FLUSH)==Z_OK);
    REQUIRE(gzsetparams(out,1,Z_DEFAULT_STRATEGY)==Z_OK);
    REQUIRE(gzwrite(out,plain+65536,65537)==65537);
    REQUIRE(gztell(out)==7+sizeof plain && gzclose(out)==Z_OK);
    out=gzopen(argv[1],"ab");
    REQUIRE(out && gzputs(out,"end")==3 && gzclose(out)==Z_OK);

    gzFile in=gzopen(argv[1],"rb");
    REQUIRE(in && gzbuffer(in,512)==0);
    char line[32];
    REQUIRE(gzgets(in,line,sizeof line) && !strcmp(line,"K64 64\n"));
    REQUIRE(gzseek(in,65543,SEEK_SET)==65543 && gzgetc(in)==plain[65536]);
    REQUIRE(gzrewind(in)==0 && gzseek(in,7,SEEK_SET)==7);
    REQUIRE(gzread(in,restored,sizeof restored)==sizeof restored);
    REQUIRE(!memcmp(restored,plain,sizeof plain));
    REQUIRE(gzread(in,line,sizeof line)==3 && !memcmp(line,"end",3));
    REQUIRE(gzeof(in) && gzclose(in)==Z_OK);
    puts("libz OK");
    return 0;
}
