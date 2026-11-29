#include "common/common.h"
#include "common/jpeglib.h"

/* jmemmgr.c: the IJG JPEG library's (release 5) memory manager */

#define MAX_ALLOC_CHUNK 1000000000L
#define MIN_SLOP 50
#define JERR_BAD_POOL_ID 0x0B
#define JERR_WIDTH_OVERFLOW 0x3E

typedef union small_pool_struct *small_pool_ptr;
typedef union small_pool_struct {
  struct {
    small_pool_ptr next;
    ulong bytes_used;
    ulong bytes_left;
  } hdr;
  double dummy;
} small_pool_hdr;

typedef union large_pool_struct *large_pool_ptr;
typedef union large_pool_struct {
  struct {
    large_pool_ptr next;
    ulong bytes_used;
    ulong bytes_left;
  } hdr;
  double dummy;
} large_pool_hdr;

typedef struct backing_store_struct {
  void (*read_backing_store)(j_common_ptr cinfo, struct backing_store_struct *info, void *buffer_address,
                             long file_offset, long byte_count);
  void (*write_backing_store)(j_common_ptr cinfo, struct backing_store_struct *info, void *buffer_address,
                              long file_offset, long byte_count);
  void (*close_backing_store)(j_common_ptr cinfo, struct backing_store_struct *info);
} backing_store_info;

typedef struct jvirt_array_control *jvirt_array_ptr;
struct jvirt_array_control {
  void *mem_buffer;
  ulong rows_in_array;
  ulong samplesperrow;
  ulong unitheight;
  ulong rows_in_mem;
  ulong rowsperchunk;
  ulong cur_start_row;
  long dirty;
  long b_s_open;
  jvirt_array_ptr next;
  backing_store_info b_s_info;
  uchar unk_34[0x40];
};

typedef struct {
  struct jpeg_memory_mgr pub;
  small_pool_ptr small_list[JPOOL_NUMPOOLS];
  large_pool_ptr large_list[JPOOL_NUMPOOLS];
  jvirt_array_ptr virt_sarray_list;
  jvirt_array_ptr virt_barray_list;
  long total_space_allocated;
  ulong last_rowsperchunk;
} my_memory_mgr;

typedef my_memory_mgr *my_mem_ptr;

static const ulong first_pool_slop[JPOOL_NUMPOOLS] = {1600, 16000};
static const ulong extra_pool_slop[JPOOL_NUMPOOLS] = {0, 5000};

void *jpeg_get_small(j_common_ptr cinfo, ulong sizeofobject);
void jpeg_free_small(j_common_ptr cinfo, void *object, ulong sizeofobject);
void *jpeg_get_large(j_common_ptr cinfo, ulong sizeofobject);
void jpeg_free_large(j_common_ptr cinfo, void *object, ulong sizeofobject);
long jpeg_mem_init(j_common_ptr cinfo);
void jpeg_mem_term(j_common_ptr cinfo);
long jround_up(long a, long b);
void *alloc_sarray();
void *alloc_barray();
void *alloc_small(j_common_ptr cinfo, long pool_id, ulong sizeofobject);
void *alloc_large(j_common_ptr cinfo, long pool_id, ulong sizeofobject);
void free_pool(j_common_ptr cinfo, long pool_id);
void realize_virt_arrays();
void *access_virt_sarray();
void *access_virt_barray();

void do_sarray_io(j_common_ptr cinfo, jvirt_array_ptr ptr, long writing);
void do_barray_io(j_common_ptr cinfo, jvirt_array_ptr ptr, long writing);

long jpeg_mem_available(j_common_ptr cinfo, long min_bytes_needed, long max_bytes_needed, long already_allocated);
void jpeg_open_backing_store(j_common_ptr cinfo, backing_store_info *info, long total_bytes_needed);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

void out_of_memory(j_common_ptr cinfo, long which) {
  ERREXIT1(cinfo, JERR_OUT_OF_MEMORY, which);
}

void *alloc_small(j_common_ptr cinfo, long pool_id, ulong sizeofobject) {
  my_mem_ptr mem;
  small_pool_ptr hdr_ptr;
  small_pool_ptr prev_hdr_ptr;
  char *data_ptr;
  ulong odd_bytes;
  ulong min_request;
  ulong slop;

  mem = (my_mem_ptr)cinfo->mem;
  if (sizeofobject > (ulong)(MAX_ALLOC_CHUNK - sizeof(small_pool_hdr))) {
    out_of_memory(cinfo, 1);
  }
  odd_bytes = sizeofobject % sizeof(double);
  if (odd_bytes > 0) {
    sizeofobject += sizeof(double) - odd_bytes;
  }
  if (pool_id < 0 || pool_id >= JPOOL_NUMPOOLS) {
    ERREXIT1(cinfo, JERR_BAD_POOL_ID, pool_id);
  }
  prev_hdr_ptr = NULL;
  hdr_ptr = mem->small_list[pool_id];
  while (hdr_ptr != NULL) {
    if (hdr_ptr->hdr.bytes_left >= sizeofobject) {
      break;
    }
    prev_hdr_ptr = hdr_ptr;
    hdr_ptr = hdr_ptr->hdr.next;
  }
  if (hdr_ptr == NULL) {
    min_request = sizeofobject + sizeof(small_pool_hdr);
    if (prev_hdr_ptr == NULL) {
      slop = first_pool_slop[pool_id];
    } else {
      slop = extra_pool_slop[pool_id];
    }
    if (slop > (ulong)(MAX_ALLOC_CHUNK - min_request)) {
      slop = (ulong)(MAX_ALLOC_CHUNK - min_request);
    }
    for (;;) {
      hdr_ptr = (small_pool_ptr)jpeg_get_small(cinfo, min_request + slop);
      if (hdr_ptr != NULL) {
        break;
      }
      slop /= 2;
      if (slop < MIN_SLOP) {
        out_of_memory(cinfo, 2);
      }
    }
    mem->total_space_allocated += min_request + slop;
    hdr_ptr->hdr.next = NULL;
    hdr_ptr->hdr.bytes_used = 0;
    hdr_ptr->hdr.bytes_left = sizeofobject + slop;
    if (prev_hdr_ptr == NULL) {
      mem->small_list[pool_id] = hdr_ptr;
    } else {
      prev_hdr_ptr->hdr.next = hdr_ptr;
    }
  }
  data_ptr = (char *)(hdr_ptr + 1);
  data_ptr += hdr_ptr->hdr.bytes_used;
  hdr_ptr->hdr.bytes_used += sizeofobject;
  hdr_ptr->hdr.bytes_left -= sizeofobject;
  return data_ptr;
}

void *alloc_large(j_common_ptr cinfo, long pool_id, ulong sizeofobject) {
  my_mem_ptr mem;
  large_pool_ptr hdr_ptr;
  ulong odd_bytes;

  mem = (my_mem_ptr)cinfo->mem;
  if (sizeofobject > (ulong)(MAX_ALLOC_CHUNK - sizeof(large_pool_hdr))) {
    out_of_memory(cinfo, 3);
  }
  odd_bytes = sizeofobject % sizeof(double);
  if (odd_bytes > 0) {
    sizeofobject += sizeof(double) - odd_bytes;
  }
  if (pool_id < 0 || pool_id >= JPOOL_NUMPOOLS) {
    ERREXIT1(cinfo, JERR_BAD_POOL_ID, pool_id);
  }
  hdr_ptr = (large_pool_ptr)jpeg_get_large(cinfo, sizeofobject + sizeof(large_pool_hdr));
  if (hdr_ptr == NULL) {
    out_of_memory(cinfo, 4);
  }
  mem->total_space_allocated += sizeofobject + sizeof(large_pool_hdr);
  hdr_ptr->hdr.next = mem->large_list[pool_id];
  hdr_ptr->hdr.bytes_used = sizeofobject;
  hdr_ptr->hdr.bytes_left = 0;
  mem->large_list[pool_id] = hdr_ptr;
  return hdr_ptr + 1;
}

void *alloc_sarray(j_common_ptr cinfo, long pool_id, ulong samplesperrow, ulong numrows) {
  my_mem_ptr mem = (my_mem_ptr)cinfo->mem;
  uchar **result;
  uchar *workspace;
  ulong rowsperchunk;
  ulong currow;
  ulong i;
  long ltemp;

  ltemp = (MAX_ALLOC_CHUNK - sizeof(large_pool_hdr)) / ((long)samplesperrow * sizeof(uchar));
  if (ltemp <= 0) {
    ERREXIT(cinfo, JERR_WIDTH_OVERFLOW);
  }
  if (ltemp < (long)numrows) {
    rowsperchunk = ltemp;
  } else {
    rowsperchunk = numrows;
  }
  mem->last_rowsperchunk = rowsperchunk;
  result = alloc_small(cinfo, pool_id, numrows * sizeof(uchar *));
  currow = 0;
  while (currow < numrows) {
    rowsperchunk = rowsperchunk < numrows - currow ? rowsperchunk : numrows - currow;
    workspace = alloc_large(cinfo, pool_id, rowsperchunk * samplesperrow * sizeof(uchar));
    for (i = rowsperchunk; i > 0; i--) {
      result[currow++] = workspace;
      workspace += samplesperrow;
    }
  }
  return result;
}

void *alloc_barray(j_common_ptr cinfo, long pool_id, ulong blocksperrow, ulong numrows) {
  my_mem_ptr mem = (my_mem_ptr)cinfo->mem;
  JBLOCK **result;
  JBLOCK *workspace;
  ulong rowsperchunk;
  ulong currow;
  ulong i;
  long ltemp;

  ltemp = (MAX_ALLOC_CHUNK - sizeof(large_pool_hdr)) / ((long)blocksperrow * sizeof(JBLOCK));
  if (ltemp <= 0) {
    ERREXIT(cinfo, JERR_WIDTH_OVERFLOW);
  }
  if (ltemp < (long)numrows) {
    rowsperchunk = ltemp;
  } else {
    rowsperchunk = numrows;
  }
  mem->last_rowsperchunk = rowsperchunk;
  result = alloc_small(cinfo, pool_id, numrows * sizeof(JBLOCK *));
  currow = 0;
  while (currow < numrows) {
    rowsperchunk = rowsperchunk < numrows - currow ? rowsperchunk : numrows - currow;
    workspace = alloc_large(cinfo, pool_id, rowsperchunk * blocksperrow * sizeof(JBLOCK));
    for (i = rowsperchunk; i > 0; i--) {
      result[currow++] = workspace;
      workspace += blocksperrow;
    }
  }
  return result;
}

jvirt_array_ptr request_virt_sarray(j_common_ptr cinfo, long pool_id, ulong samplesperrow, ulong numrows,
                                    ulong unitheight) {
  my_mem_ptr mem;
  jvirt_array_ptr result;

  mem = (my_mem_ptr)cinfo->mem;
  if (pool_id != JPOOL_IMAGE) {
    ERREXIT1(cinfo, JERR_BAD_POOL_ID, pool_id);
  }
  numrows = jround_up(numrows, unitheight);
  result = alloc_small(cinfo, pool_id, sizeof(struct jvirt_array_control));
  result->mem_buffer = NULL;
  result->rows_in_array = numrows;
  result->samplesperrow = samplesperrow;
  result->unitheight = unitheight;
  result->b_s_open = 0;
  result->next = mem->virt_sarray_list;
  mem->virt_sarray_list = result;
  return result;
}

jvirt_array_ptr request_virt_barray(j_common_ptr cinfo, long pool_id, ulong blocksperrow, ulong numrows,
                                    ulong unitheight) {
  my_mem_ptr mem;
  jvirt_array_ptr result;

  mem = (my_mem_ptr)cinfo->mem;
  if (pool_id != JPOOL_IMAGE) {
    ERREXIT1(cinfo, JERR_BAD_POOL_ID, pool_id);
  }
  numrows = jround_up(numrows, unitheight);
  result = alloc_small(cinfo, pool_id, sizeof(struct jvirt_array_control));
  result->mem_buffer = NULL;
  result->rows_in_array = numrows;
  result->samplesperrow = blocksperrow;
  result->unitheight = unitheight;
  result->b_s_open = 0;
  result->next = mem->virt_barray_list;
  mem->virt_barray_list = result;
  return result;
}

void realize_virt_arrays(j_common_ptr cinfo) {
  my_mem_ptr mem = (my_mem_ptr)cinfo->mem;
  long space_per_unitheight, maximum_space, avail_mem;
  long unitheights, max_unitheights;
  jvirt_array_ptr sptr;
  jvirt_array_ptr bptr;

  space_per_unitheight = 0;
  maximum_space = 0;
  for (sptr = mem->virt_sarray_list; sptr != NULL; sptr = sptr->next) {
    if (sptr->mem_buffer == NULL) {
      space_per_unitheight += (long)sptr->unitheight * (long)sptr->samplesperrow * sizeof(uchar);
      maximum_space += (long)sptr->rows_in_array * (long)sptr->samplesperrow * sizeof(uchar);
    }
  }
  for (bptr = mem->virt_barray_list; bptr != NULL; bptr = bptr->next) {
    if (bptr->mem_buffer == NULL) {
      space_per_unitheight += (long)bptr->unitheight * (long)bptr->samplesperrow * sizeof(JBLOCK);
      maximum_space += (long)bptr->rows_in_array * (long)bptr->samplesperrow * sizeof(JBLOCK);
    }
  }
  if (space_per_unitheight <= 0) {
    return;
  }
  avail_mem = jpeg_mem_available(cinfo, space_per_unitheight, maximum_space, mem->total_space_allocated);
  if (avail_mem >= maximum_space) {
    max_unitheights = 1000000000L;
  } else {
    max_unitheights = avail_mem / space_per_unitheight;
    if (max_unitheights <= 0) {
      max_unitheights = 1;
    }
  }
  for (sptr = mem->virt_sarray_list; sptr != NULL; sptr = sptr->next) {
    if (sptr->mem_buffer == NULL) {
      unitheights = ((long)sptr->rows_in_array - 1L) / sptr->unitheight + 1L;
      if (unitheights <= max_unitheights) {
        sptr->rows_in_mem = sptr->rows_in_array;
      } else {
        sptr->rows_in_mem = max_unitheights * sptr->unitheight;
        jpeg_open_backing_store(cinfo, &sptr->b_s_info,
                                (long)sptr->rows_in_array * (long)sptr->samplesperrow * (long)sizeof(uchar));
        sptr->b_s_open = 1;
      }
      sptr->mem_buffer = alloc_sarray(cinfo, JPOOL_IMAGE, sptr->samplesperrow, sptr->rows_in_mem);
      sptr->rowsperchunk = mem->last_rowsperchunk;
      sptr->cur_start_row = 0;
      sptr->dirty = 0;
    }
  }
  for (bptr = mem->virt_barray_list; bptr != NULL; bptr = bptr->next) {
    if (bptr->mem_buffer == NULL) {
      unitheights = ((long)bptr->rows_in_array - 1L) / bptr->unitheight + 1L;
      if (unitheights <= max_unitheights) {
        bptr->rows_in_mem = bptr->rows_in_array;
      } else {
        bptr->rows_in_mem = max_unitheights * bptr->unitheight;
        jpeg_open_backing_store(cinfo, &bptr->b_s_info,
                                (long)bptr->rows_in_array * (long)bptr->samplesperrow * (long)sizeof(JBLOCK));
        bptr->b_s_open = 1;
      }
      bptr->mem_buffer = alloc_barray(cinfo, JPOOL_IMAGE, bptr->samplesperrow, bptr->rows_in_mem);
      bptr->rowsperchunk = mem->last_rowsperchunk;
      bptr->cur_start_row = 0;
      bptr->dirty = 0;
    }
  }
}

void do_sarray_io(j_common_ptr cinfo, jvirt_array_ptr ptr, long writing) {
  long bytesperrow, file_offset, byte_count, rows, i;

  bytesperrow = (long)ptr->samplesperrow * sizeof(uchar);
  file_offset = ptr->cur_start_row * bytesperrow;
  for (i = 0; i < (long)ptr->rows_in_mem; i += ptr->rowsperchunk) {
    rows = MIN((long)ptr->rowsperchunk, (long)ptr->rows_in_mem - i);
    rows = MIN(rows, (long)ptr->rows_in_array - ((long)ptr->cur_start_row + i));
    if (rows <= 0) {
      break;
    }
    byte_count = rows * bytesperrow;
    if (writing) {
      (*ptr->b_s_info.write_backing_store)(cinfo, &ptr->b_s_info, ((void **)ptr->mem_buffer)[i], file_offset,
                                           byte_count);
    } else {
      (*ptr->b_s_info.read_backing_store)(cinfo, &ptr->b_s_info, ((void **)ptr->mem_buffer)[i], file_offset,
                                          byte_count);
    }
    file_offset += byte_count;
  }
}

void do_barray_io(j_common_ptr cinfo, jvirt_array_ptr ptr, long writing) {
  long bytesperrow, file_offset, byte_count, rows, i;

  bytesperrow = (long)ptr->samplesperrow * sizeof(JBLOCK);
  file_offset = ptr->cur_start_row * bytesperrow;
  for (i = 0; i < (long)ptr->rows_in_mem; i += ptr->rowsperchunk) {
    rows = MIN((long)ptr->rowsperchunk, (long)ptr->rows_in_mem - i);
    rows = MIN(rows, (long)ptr->rows_in_array - ((long)ptr->cur_start_row + i));
    if (rows <= 0) {
      break;
    }
    byte_count = rows * bytesperrow;
    if (writing) {
      (*ptr->b_s_info.write_backing_store)(cinfo, &ptr->b_s_info, ((void **)ptr->mem_buffer)[i], file_offset,
                                           byte_count);
    } else {
      (*ptr->b_s_info.read_backing_store)(cinfo, &ptr->b_s_info, ((void **)ptr->mem_buffer)[i], file_offset,
                                          byte_count);
    }
    file_offset += byte_count;
  }
}

void *access_virt_sarray(j_common_ptr cinfo, jvirt_array_ptr ptr, ulong start_row, long writable) {
  if (start_row >= ptr->rows_in_array || ptr->mem_buffer == NULL) {
    cinfo->err->msg_code = 0xF;
    (*cinfo->err->error_exit)(cinfo);
  }
  if (start_row < ptr->cur_start_row || start_row + ptr->unitheight > ptr->cur_start_row + ptr->rows_in_mem) {
    if (!ptr->b_s_open) {
      cinfo->err->msg_code = 0x3D;
      (*cinfo->err->error_exit)(cinfo);
    }
    if (ptr->dirty) {
      do_sarray_io(cinfo, ptr, 1);
      ptr->dirty = 0;
    }
    if (start_row > ptr->cur_start_row) {
      ptr->cur_start_row = start_row;
    } else {
      long ltemp;

      ltemp = (long)start_row + (long)ptr->unitheight - (long)ptr->rows_in_mem;
      if (ltemp < 0) {
        ltemp = 0;
      }
      ptr->cur_start_row = ltemp;
    }
    if (!writable) {
      do_sarray_io(cinfo, ptr, 0);
    }
  }
  if (writable) {
    ptr->dirty = 1;
  }
  return (uchar **)ptr->mem_buffer + (start_row - ptr->cur_start_row);
}

void *access_virt_barray(j_common_ptr cinfo, jvirt_array_ptr ptr, ulong start_row, long writable) {
  if (start_row >= ptr->rows_in_array || ptr->mem_buffer == NULL) {
    cinfo->err->msg_code = 0xF;
    (*cinfo->err->error_exit)(cinfo);
  }
  if (start_row < ptr->cur_start_row || start_row + ptr->unitheight > ptr->cur_start_row + ptr->rows_in_mem) {
    if (!ptr->b_s_open) {
      cinfo->err->msg_code = 0x3D;
      (*cinfo->err->error_exit)(cinfo);
    }
    if (ptr->dirty) {
      do_barray_io(cinfo, ptr, 1);
      ptr->dirty = 0;
    }
    if (start_row > ptr->cur_start_row) {
      ptr->cur_start_row = start_row;
    } else {
      long ltemp;

      ltemp = (long)start_row + (long)ptr->unitheight - (long)ptr->rows_in_mem;
      if (ltemp < 0) {
        ltemp = 0;
      }
      ptr->cur_start_row = ltemp;
    }
    if (!writable) {
      do_barray_io(cinfo, ptr, 0);
    }
  }
  if (writable) {
    ptr->dirty = 1;
  }
  return (JBLOCK **)ptr->mem_buffer + (start_row - ptr->cur_start_row);
}

void free_pool(j_common_ptr cinfo, long pool_id) {
  my_mem_ptr mem;
  small_pool_ptr shdr_ptr;
  large_pool_ptr lhdr_ptr;
  ulong space_freed;
  jvirt_array_ptr sptr;
  jvirt_array_ptr bptr;
  small_pool_ptr next_shdr_ptr;
  large_pool_ptr next_lhdr_ptr;

  mem = (my_mem_ptr)cinfo->mem;
  if (pool_id < 0 || pool_id >= JPOOL_NUMPOOLS) {
    ERREXIT1(cinfo, JERR_BAD_POOL_ID, pool_id);
  }
  if (pool_id == JPOOL_IMAGE) {
    for (sptr = mem->virt_sarray_list; sptr != NULL; sptr = sptr->next) {
      if (sptr->b_s_open) {
        sptr->b_s_open = 0;
        (*sptr->b_s_info.close_backing_store)(cinfo, &sptr->b_s_info);
      }
    }
    mem->virt_sarray_list = NULL;
    for (bptr = mem->virt_barray_list; bptr != NULL; bptr = bptr->next) {
      if (bptr->b_s_open) {
        bptr->b_s_open = 0;
        (*bptr->b_s_info.close_backing_store)(cinfo, &bptr->b_s_info);
      }
    }
    mem->virt_barray_list = NULL;
  }
  lhdr_ptr = mem->large_list[pool_id];
  mem->large_list[pool_id] = NULL;
  while (1) {
    if (lhdr_ptr == NULL) {
      break;
    }
    next_lhdr_ptr = lhdr_ptr->hdr.next;
    space_freed = lhdr_ptr->hdr.bytes_used + lhdr_ptr->hdr.bytes_left + sizeof(large_pool_hdr);
    jpeg_free_large(cinfo, lhdr_ptr, space_freed);
    mem->total_space_allocated -= space_freed;
    lhdr_ptr = next_lhdr_ptr;
  }
  shdr_ptr = mem->small_list[pool_id];
  mem->small_list[pool_id] = NULL;
  while (1) {
    if (shdr_ptr == NULL) {
      break;
    }
    next_shdr_ptr = shdr_ptr->hdr.next;
    space_freed = shdr_ptr->hdr.bytes_used + shdr_ptr->hdr.bytes_left + sizeof(small_pool_hdr);
    jpeg_free_small(cinfo, shdr_ptr, space_freed);
    mem->total_space_allocated -= space_freed;
    shdr_ptr = next_shdr_ptr;
  }
}

void self_destruct(j_common_ptr cinfo) {
  long pool;

  for (pool = JPOOL_NUMPOOLS - 1; pool >= JPOOL_PERMANENT; pool--) {
    free_pool(cinfo, pool);
  }
  jpeg_free_small(cinfo, cinfo->mem, sizeof(my_memory_mgr));
  cinfo->mem = NULL;
  jpeg_mem_term(cinfo);
}

void jinit_memory_mgr(j_common_ptr cinfo) {
  my_mem_ptr mem;
  long max_to_use;
  long pool;

  cinfo->mem = NULL;
  max_to_use = jpeg_mem_init(cinfo);
  mem = (my_mem_ptr)jpeg_get_small(cinfo, sizeof(my_memory_mgr));
  if (mem == NULL) {
    jpeg_mem_term(cinfo);
    ERREXIT1(cinfo, JERR_OUT_OF_MEMORY, 0);
  }
  mem->pub.alloc_small = alloc_small;
  mem->pub.alloc_large = alloc_large;
  mem->pub.alloc_sarray = alloc_sarray;
  mem->pub.alloc_barray = alloc_barray;
  mem->pub.request_virt_sarray = request_virt_sarray;
  mem->pub.request_virt_barray = request_virt_barray;
  mem->pub.realize_virt_arrays = realize_virt_arrays;
  mem->pub.access_virt_sarray = access_virt_sarray;
  mem->pub.access_virt_barray = access_virt_barray;
  mem->pub.free_pool = free_pool;
  mem->pub.self_destruct = self_destruct;
  mem->pub.max_memory_to_use = max_to_use;
  for (pool = JPOOL_NUMPOOLS - 1; pool >= JPOOL_PERMANENT; pool--) {
    mem->small_list[pool] = NULL;
    mem->large_list[pool] = NULL;
  }
  mem->virt_sarray_list = NULL;
  mem->virt_barray_list = NULL;
  mem->total_space_allocated = sizeof(my_memory_mgr);
  cinfo->mem = &mem->pub;
}
