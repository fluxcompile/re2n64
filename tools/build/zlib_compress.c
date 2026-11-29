/* zlib_compress LEVEL MEMLEVEL WINDOWBITS < in > out
 * One zlib stream of the whole input, deflated in a single call. Built against zlib 1.0.4
 * by tools/build/compress_blocks.py. */
#include <stdio.h>
#include <stdlib.h>
#include "zlib.h"
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

static unsigned char in[1 << 22], out[1 << 22];

int main(int argc, char **argv) {
    z_stream s = {0};
    size_t n;

    if (argc != 4) {
        fprintf(stderr, "usage: %s LEVEL MEMLEVEL WINDOWBITS < in > out\n", argv[0]);
        return 1;
    }
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    n = fread(in, 1, sizeof in, stdin);
    if (deflateInit2(&s, atoi(argv[1]), Z_DEFLATED, atoi(argv[3]), atoi(argv[2]), Z_DEFAULT_STRATEGY) != Z_OK)
        return 2;
    s.next_in = in;
    s.avail_in = n;
    s.next_out = out;
    s.avail_out = sizeof out;
    if (deflate(&s, Z_FINISH) != Z_STREAM_END)
        return 3;
    fwrite(out, 1, s.total_out, stdout);
    return deflateEnd(&s) != Z_OK;
}
