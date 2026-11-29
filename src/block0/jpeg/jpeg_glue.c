#include "common/common.h"
#include "common/jpeglib.h"
#include "block0/jpeg_glue.h"

/* a message: GCC writes a file-scope table of plain pointers before its strings, and these strings come
   first, as in the original; a zero-width bit-field in the element makes it write them in order */

/* the add-on messages, codes 1000 (JMSG_FIRSTADDONCODE) to 1043 (JMSG_LASTADDONCODE) */
const JPEG_MESSAGE cdjpeg_message_table[] = {
  {NULL},
  {"Unsupported BMP colormap format"},
  {"Only 8- and 24-bit BMP files are supported"},
  {"Invalid BMP file: bad header length"},
  {"Invalid BMP file: biPlanes not equal to 1"},
  {"BMP output must be grayscale or RGB"},
  {"Sorry, compressed BMPs not yet supported"},
  {"Not a BMP file - does not start with BM"},
  {"%ux%u 24-bit BMP image"},
  {"%ux%u 8-bit colormapped BMP image"},
  {"%ux%u 24-bit OS2 BMP image"},
  {"%ux%u 8-bit colormapped OS2 BMP image"},
  {"GIF output got confused"},
  {"Bogus GIF codesize %d"},
  {"GIF output must be grayscale or RGB"},
  {"Too few images in GIF file"},
  {"Not a GIF file"},
  {"%ux%ux%d GIF image"},
  {"Warning: unexpected GIF version number '%c%c%c'"},
  {"Ignoring GIF extension block of type 0x%02x"},
  {"Caution: nonsquare pixels in input"},
  {"Corrupt data in GIF file"},
  {"Bogus char 0x%02x in GIF file, ignoring"},
  {"Premature end of GIF image"},
  {"Ran out of GIF bits"},
  {"PPM output must be grayscale or RGB"},
  {"Nonnumeric data in PPM file"},
  {"Not a PPM file"},
  {"%ux%u PGM image"},
  {"%ux%u text PGM image"},
  {"%ux%u PPM image"},
  {"%ux%u text PPM image"},
  {"Unsupported Targa colormap format"},
  {"Invalid or unsupported Targa file"},
  {"Targa output must be grayscale or RGB"},
  {"%ux%u RGB Targa image"},
  {"%ux%u grayscale Targa image"},
  {"%ux%u colormapped Targa image"},
  {"Color map file is invalid or of unsupported format"},
  {"Output file format cannot handle %d colormap entries"},
  {"ungetc failed"},
  {"Unrecognized input file format --- perhaps you need -targa"},
  {"Unsupported output file format"},
  {NULL}
};

struct jpeg_error_mgr *jpeg_std_error(struct jpeg_error_mgr *err);

void jpeg_create_decompress(j_decompress_ptr cinfo);

void jpeg_set_marker_processor(j_decompress_ptr cinfo, long marker_code, jpeg_marker_parser_method routine);

void jpeg_stdio_src(j_decompress_ptr cinfo, void *infile);

long jpeg_read_header(j_decompress_ptr cinfo, long require_image);

OUT_DEST *Output_setup(j_decompress_ptr cinfo, long a);

void jpeg_start_decompress(j_decompress_ptr cinfo);

ulong jpeg_read_scanlines(j_decompress_ptr cinfo, uchar **scanlines, ulong max_lines);

void jpeg_finish_decompress(j_decompress_ptr cinfo);

void jpeg_destroy_decompress(j_decompress_ptr cinfo);

long Jpeg_read_byte(j_decompress_ptr cinfo) {
  struct jpeg_source_mgr *src = cinfo->src;

  if (src->bytes_in_buffer == 0) {
    if (!(*src->fill_input_buffer)(cinfo)) {
      ERREXIT(cinfo, 0x11);
    }
  }
  src->bytes_in_buffer--;
  return *src->next_input_byte++;
}

long Jpeg_skip_marker(j_decompress_ptr cinfo) {
  long length;

  length = Jpeg_read_byte(cinfo) << 8;
  length += Jpeg_read_byte(cinfo);
  for (length -= 3; length >= 0; length--) {
    Jpeg_read_byte(cinfo);
  }
  return 1;
}

long Decode_wrapper(void *pDst, ulong Id) {
  struct jpeg_decompress_struct cinfo;
  struct jpeg_error_mgr jerr;
  OUT_DEST *dest_mgr;
  ulong num_scanlines;

  if (!File_check(Id)) {
    return 1;
  }
  cinfo.err = jpeg_std_error(&jerr);
  jpeg_create_decompress(&cinfo);
  jerr.addon_message_table = (const char *const *)cdjpeg_message_table;
  jerr.first_addon_message = 1000;
  jerr.last_addon_message = 0x413;
  jpeg_set_marker_processor(&cinfo, 0xfe, Jpeg_skip_marker);
  jpeg_stdio_src(&cinfo, (void *)(ulong)Id);
  jpeg_read_header(&cinfo, 1);
  dest_mgr = Output_setup(&cinfo, 0);
  dest_mgr->output_file = pDst;
  jpeg_start_decompress(&cinfo);
  while (cinfo.output_scanline < cinfo.output_height) {
    num_scanlines = jpeg_read_scanlines(&cinfo, dest_mgr->buffer, dest_mgr->buffer_height);
    (*dest_mgr->put_pixel_rows)(&cinfo, dest_mgr, num_scanlines);
  }
  (*dest_mgr->finish_output)(&cinfo, dest_mgr);
  jpeg_finish_decompress(&cinfo);
  jpeg_destroy_decompress(&cinfo);
  return 0;
}
