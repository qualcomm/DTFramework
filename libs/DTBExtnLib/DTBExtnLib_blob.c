// Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
// SPDX-License-Identifier: BSD-3-Clause Clear

/** @file DTBExtnLib_blob.c
  FdtLib (edk2) Extended APIs
**/

/*===========================================================================
                        INCLUDE FILES
===========================================================================*/

#include "libfdt.h"
#include "DTBExtnLib.h"
#include "DTBInternals.h"
#include "DTBExtnLib_env.h"

/* PORT_ARMv8 is defined in DTBExtnLib.inf (DXE build).  PUTS is a no-op in
   non-INSTRUMENTATION builds, so use EDK2 DEBUG directly for blob logging. */
#if defined (PORT_ARMv8) && !defined (INSTRUMENTATION)
  #include <Library/DebugLib.h>
  #define DTB_BLOB_LOG(fmt, ...)  DEBUG ((DEBUG_ERROR, fmt, ##__VA_ARGS__))
#else
  #define DTB_BLOB_LOG(fmt, ...)
#endif

/*=========================================================================
     Default Defines
==========================================================================*/

/*=========================================================================
     Local Static Variables
==========================================================================*/
static const void  *dtb_blob[DTB_MAX_BLOB_ID] = { NULL, NULL, NULL, NULL, NULL };

/*=========================================================================
     Globals
==========================================================================*/
Config  dtb_config = { 0, 0, 0 };

/*=========================================================================
      Public APIs
==========================================================================*/

/**
 * dtb_extn_check_for_valid_blob - Sanity check blob pointer
 * @blob: pointer to the device tree blob
 * @bsize: size of blob
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 *
 * FdtLib calls: fdt_check_header()
 */
int
dtb_extn_check_for_valid_blob (
  const void  *blob,
  size_t      bsize
  )
{
  int  ret_value;

 #ifdef INSTRUMENTATION
  char  ibuffer[DTB_LINE_BUF_SIZE];
 #endif

  PTR_CHECK (blob);

  /* sanity check dtb blob */
  /* 1) passed in size must be >= FDT header */
  if (bsize < FDT_V17_SIZE) {
    ret_value = -FDT_ERR_NOSPACE;
    goto exit;
  }

  /* 2) use internal function to check header */
  ret_value = fdt_check_header (blob);
  if (DTB_ERR_NOERROR != ret_value) {
    if (dtb_config.verbose) {
      PUTS ("blob failed fdt_check_header");
    }

    ret_value = -FDT_ERR_BADMAGIC;
    goto exit;
  }

  /* 3) Sanity check each field in header... */
  /* 3.a) confirm blob will fit into buffer (it isn't truncated) */
  if (bsize < fdt_totalsize (blob)) {
    ret_value = -FDT_ERR_NOSPACE;
    goto exit;
  }

  /* 3.b) confirm offset to structure is within bsize */
  if (bsize < fdt_off_dt_struct (blob)) {
    ret_value = -FDT_ERR_NOSPACE;
    goto exit;
  }

  /* 3.c) confirm offset to strings is within bsize */
  if (bsize < fdt_off_dt_strings (blob)) {
    ret_value = -FDT_ERR_NOSPACE;
    goto exit;
  }

  /* 3.d) confirm offset to memory reserve map is within bsize */
  if (bsize < fdt_off_mem_rsvmap (blob)) {
    ret_value = -FDT_ERR_NOSPACE;
    goto exit;
  }

  /* 3.e) confirm whole strings is within bsize */
  if (bsize < (fdt_off_dt_strings (blob)+fdt_size_dt_strings (blob))) {
    ret_value = -FDT_ERR_NOSPACE;
    goto exit;
  }

  /* 3.f) confirm whole structure is within bsize */
  if (bsize < (fdt_off_dt_struct (blob)+fdt_size_dt_struct (blob))) {
    ret_value = -FDT_ERR_NOSPACE;
    goto exit;
  }

exit:
  if (dtb_config.trace) {
    SNPRINTF (ibuffer, DTB_LINE_BUF_SIZE, "[%a][%d]..[%p][%ld]", __func__, ret_value, blob, bsize);
    PUTS (ibuffer);
  }

  return ret_value;
}

/**
 * dtb_extn_set_blob_handle - init DTB handle to point to blob in memory
 * @blob: pointer to the device tree blob
 * @bsize: size of blob
 * @blob_id: index for requested blob
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 *
 * FdtLib calls: fdt_check_header()
 */
int
dtb_extn_set_blob_handle (
  const void  *blob,
  size_t      bsize,
  int         blob_id
  )
{
  int              ret_value;
  dtb_extn_node_handle  node;

 #ifdef INSTRUMENTATION
  char  ibuffer[DTB_LINE_BUF_SIZE];
 #endif

  PTR_CHECK (blob);
  BLOBID_CHECK (blob_id);

  /* sanity check dtb blob */
  ret_value = dtb_extn_check_for_valid_blob (blob, bsize);

  if (DTB_ERR_NOERROR == ret_value) {
    /* blob passes checks... */
    ret_value = dtb_extn_get_node_handle (&node, blob, "/sw/boot");
    if (DTB_ERR_NOERROR == ret_value) {
      ret_value = dtb_extn_get_uint32_prop_list (&node, "config", (void *)&dtb_config, sizeof (Config));
      if (DTB_ERR_NOERROR == ret_value) {
        SNPRINTF (
                  ibuffer,
                  DTB_LINE_BUF_SIZE,
                  "DTBExtnLib config  client[%x].trace[%x].verbose[%x]",
                  dtb_config.client,
                  dtb_config.trace,
                  dtb_config.verbose
                  );
        PUTS (ibuffer);
      }
    }

    ret_value         = DTB_ERR_NOERROR;
    dtb_blob[blob_id] = blob;
  }

  if (dtb_config.trace) {
    SNPRINTF (ibuffer, DTB_LINE_BUF_SIZE, "[%a][%d]..[%p][%ld][%d]", __func__, ret_value, blob, bsize, blob_id);
    PUTS (ibuffer);
  }

  ret_value = dtb_extn_creat_dtb_hash_table (
                                 blob_id,
                                 (void *)blob
                                 );
  return ret_value;
}

/**
 * dtb_extn_get_blob_handle - return DTB handle
 * @blob: pointer to the device tree blob
 * @blob_id: index for requested blob
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int
dtb_extn_get_blob_handle (
  const void  **blob,
  int         blob_id
  )
{
  int  ret_value = DTB_ERR_NOERROR;

 #ifdef INSTRUMENTATION
  char  ibuffer[DTB_LINE_BUF_SIZE];
 #endif

  PTR_CHECK (blob);
  BLOBID_CHECK (blob_id);

  if (NULL == dtb_blob[blob_id]) {
    if (dtb_config.verbose) {
      SNPRINTF (ibuffer, DTB_LINE_BUF_SIZE, "Requested Blob Handle is NULL [%d]", blob_id);
      PUTS (ibuffer);
    }

    ret_value = -DTB_ERR_NULLPTR;
  } else {
    *blob = dtb_blob[blob_id];
  }

  if (dtb_config.trace) {
    SNPRINTF (ibuffer, DTB_LINE_BUF_SIZE, "[%a][%d]", __func__, ret_value);
    PUTS (ibuffer);
  }

  return ret_value;
}

/**
 * dtb_extn_get_blob_size - return size of blob in memory
 * @node: pointer to dtb_extn_node_handle object
 * @size: pointer to uint32 to hold DTB size (in bytes)
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int
dtb_extn_get_blob_size (
  dtb_extn_node_handle  *node,
  uint32_t         *size
  )
{
  int                ret_value = DTB_ERR_NOERROR;
  struct fdt_header  *fhdr;

 #ifdef INSTRUMENTATION
  char  ibuffer[DTB_LINE_BUF_SIZE];
 #endif

  PTR_CHECK (node);
  PTR_CHECK (node->blob);
  PTR_CHECK (size);

  fhdr = (struct fdt_header *)node->blob;

  *size = fdt_totalsize (fhdr);

  if (dtb_config.trace) {
    SNPRINTF (ibuffer, DTB_LINE_BUF_SIZE, "[%a][%d]..size[%d]", __func__, ret_value, (fdt32_t)*size);
    PUTS (ibuffer);
  }

  return ret_value;
}

/*
 * The dtb_extn_init_root_handle APIs are included here because they
 * need access to the blob_id[] table that is static to this file.
 *
 * Logically, these functions would be included in the _driver file.
 */

/**
 * dtb_extn_init_root_handle_for_driver - return dtb_extn_node_handle
 * @node: pointer to dtb_extn_node_handle object
 * @blob: pointer to the device tree blob
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int
dtb_extn_init_root_handle_for_driver (
  dtb_extn_node_handle  *node,
  const void       *blob
  )
{
  PTR_CHECK (node);
  PTR_CHECK (blob);

  node->blob   = blob;
  node->offset = -1;

  if (dtb_config.trace) {
    PUTS ((char *)__func__);
  }

  return DTB_ERR_NOERROR;
}

/**
 * dtb_extn_init_root_handle_for_driver_by_id - return dtb_extn_node_handle
 * @node: pointer to dtb_extn_node_handle object
 * @blob_id: index into blob handle array
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int
dtb_extn_init_root_handle_for_driver_by_id (
  dtb_extn_node_handle  *node,
  int              blob_id
  )
{
  PTR_CHECK (node);
  BLOBID_CHECK (blob_id);

  if (dtb_config.trace) {
    PUTS ((char *)__func__);
  }

  return dtb_extn_init_root_handle_for_driver (node, dtb_blob[blob_id]);
}

/**
 * dtb_extn_export_blob_context - snapshot dtb_blob[] into ctx->dtb_blob[]
 * @ctx: caller-allocated context struct (dtb_blob[] field written here)
 *
 * Complements dtb_extn_export_hash_context() in DTBExtnLib_node.c.
 * Call both together before building the HOB.
 */
void
dtb_extn_export_blob_context (
  dtb_extn_hash_ctx  *ctx
  )
{
  int  i;

  if (ctx == NULL) {
    return;
  }

  if (dtb_blob[DTB_DEFAULT_BLOB_ID] == NULL) {
    /* dtb_extn_set_blob_handle() was not called before export.  The HOB will
       carry a NULL DTB pointer and DXE will fail to locate the blob.
       Callers must invoke dtb_extn_set_blob_handle() first. */
    DTB_BLOB_LOG ("dtb_extn_export_blob_context: ERROR dtb_extn_set_blob_handle not called\n");
    PUTS ("dtb_extn_export_blob_context: ERROR dtb_extn_set_blob_handle not called\n");
    return;
  }

  for (i = 0; i < DTB_MAX_BLOB_ID; i++) {
    ctx->dtb_blob[i] = dtb_blob[i];
  }

 #ifdef INSTRUMENTATION
  {
    char  ibuffer[DTB_LINE_BUF_SIZE];
    SNPRINTF (ibuffer, DTB_LINE_BUF_SIZE,
              "dtb_extn_export_blob_context: blob[0]=%p blob[1]=%p blob[2]=%p blob[3]=%p blob[4]=%p",
              ctx->dtb_blob[0], ctx->dtb_blob[1], ctx->dtb_blob[2],
              ctx->dtb_blob[3], ctx->dtb_blob[4]);
    PUTS (ibuffer);
  }
 #else
  DTB_BLOB_LOG ("dtb_extn_export_blob_context: blob[0]=%p exported to HOB\n", ctx->dtb_blob[0]);
 #endif
}

/**
 * dtb_extn_import_blob_context - restore dtb_blob[] from ctx->dtb_blob[]
 * @ctx: context previously filled by dtb_extn_export_blob_context()
 *
 * Complements dtb_extn_import_hash_context() in DTBExtnLib_node.c.
 * Call both together after reading the HOB.
 */
void
dtb_extn_import_blob_context (
  const dtb_extn_hash_ctx  *ctx
  )
{
  int  i;

  if (ctx == NULL) {
    return;
  }

  for (i = 0; i < DTB_MAX_BLOB_ID; i++) {
    dtb_blob[i] = ctx->dtb_blob[i];
  }

 #ifdef INSTRUMENTATION
  {
    char  ibuffer[DTB_LINE_BUF_SIZE];
    SNPRINTF (ibuffer, DTB_LINE_BUF_SIZE,
              "dtb_extn_import_blob_context: dtb_blob[0]=%p restored from HOB ctx",
              dtb_blob[DTB_DEFAULT_BLOB_ID]);
    PUTS (ibuffer);
  }
 #else
  DTB_BLOB_LOG ("dtb_extn_import_blob_context: dtb_blob[0]=%p restored from HOB\n", dtb_blob[DTB_DEFAULT_BLOB_ID]);
 #endif
}
