#include "common/common.h"
#include "common/jpeglib.h"

/* jcomapi.c: the IJG JPEG library's (release 5) interface routines common to compression and
   decompression */

void jpeg_abort(j_common_ptr cinfo) {
  long pool;

  for (pool = JPOOL_NUMPOOLS - 1; pool > JPOOL_PERMANENT; pool--) {
    (*cinfo->mem->free_pool)(cinfo, pool);
  }
  cinfo->global_state = cinfo->is_decompressor ? DSTATE_START : CSTATE_START;
}

void jpeg_destroy(j_common_ptr cinfo) {
  if (cinfo->mem != NULL) {
    (*cinfo->mem->self_destruct)(cinfo);
  }
  cinfo->mem = NULL;
  cinfo->global_state = 0;
}

JQUANT_TBL *jpeg_alloc_quant_table(j_common_ptr cinfo) {
  JQUANT_TBL *tbl;

  tbl = (*cinfo->mem->alloc_small)(cinfo, JPOOL_PERMANENT, sizeof(JQUANT_TBL));
  tbl->sent_table = 0;
  return tbl;
}

JHUFF_TBL *jpeg_alloc_huff_table(j_common_ptr cinfo) {
  JHUFF_TBL *tbl;

  tbl = (*cinfo->mem->alloc_small)(cinfo, JPOOL_PERMANENT, sizeof(JHUFF_TBL));
  tbl->sent_table = 0;
  return tbl;
}
