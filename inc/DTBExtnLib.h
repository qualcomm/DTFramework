// Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
// SPDX-License-Identifier: BSD-3-Clause Clear

/** @file DTBExtnLib_overlay.c
  FdtLib (edk2) Extended APIs
**/

#ifndef DTBEXTNLIB_H_
#define DTBEXTNLIB_H_

/*===========================================================================
                        INCLUDE FILES
===========================================================================*/

#include "DTBDefs.h"

#ifndef TARGET_XBL
#define   uintptr_t  UINTN
#define   size_t     UINTN
#define   uint8_t    UINT8
#define   uint16_t   UINT16
#define   uint32_t   UINT32
#define   uint64_t   UINT64
#endif

/**
 * dtb_extn_node_handle - opaque handle for a node in a DTB blob
 *
 * The handle is owned by DTBExtnLib. Consumers should pass it to the
 * dtb_extn_* APIs rather than depending on its fields.
 */
typedef struct {
  const void  *blob;
  int         offset;
} dtb_extn_node_handle;

/*=========================================================================
     API Function Prototypes
==========================================================================*/
/**
 * dtb_extn_merge_overlay - Merge overlay into primary blob
 * @primary_blob:    Primary DTB tree
 * @pb_size:         size of Primary Blob
 * @overlay_blob:    Overlay DTB tree
 * @ob_size:         size of Overlay Blob
 * @merge_blob:      Merged  DTB tree
 * @mb_size: 		 size of Merge Blob
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 * 
 * FdtLib calls:
 * 		fdt_totalsize()
 * 		fdt_open_into()
 * 		fdt_overlay_apply() 
 */
int dtb_extn_merge_overlay(const void *primary_blob, size_t pb_size, void *overlay_blob, size_t ob_size, void *merge_blob, size_t mb_size);

/**
 * dtb_extn_check_for_valid_blob - Sanity check blob pointer
 * @blob: pointer to the device tree blob
 * @bsize: size of blob
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_check_for_valid_blob(const void *blob, size_t bsize);

/**
 * dtb_extn_set_blob_handle - init DTB handle to point to blob in memory
 * @blob: pointer to the device tree blob
 * @bsize: size of blob
 * @blob_id: index for requested blob
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_set_blob_handle(const void *blob, size_t bsize, int blob_id);

/**
 * dtb_extn_get_blob_handle - return DTB handle
 * @blob: pointer to the device tree blob
 * @blob_id: index for requested blob
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_blob_handle(const void **blob, int blob_id);

/**
 * dtb_extn_init_root_handle_for_driver - return dtb_extn_node_handle
 * @node: pointer to dtb_extn_node_handle object
 * @blob: pointer to the device tree blob
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_init_root_handle_for_driver(dtb_extn_node_handle *node, const void *blob);

/**
 * dtb_extn_init_root_handle_for_driver_by_id - return dtb_extn_node_handle
 * @node: pointer to dtb_extn_node_handle object
 * @blob_id: index into blob handle array
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_init_root_handle_for_driver_by_id(dtb_extn_node_handle *node, int blob_id);

/**
 * dtb_extn_get_node_handle - return dtb_extn_node_handle
 * @node: pointer to dtb_extn_node_handle object
 * @blob: pointer to the device tree blob
 * @name: pointer to node name (string)
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_node_handle(dtb_extn_node_handle *node, const void *blob, char *name);

/**
 * dtb_extn_node_copy - copy dtb_extn_node_handle_object
 * @dst: pointer to destination dtb_extn_node_handle object
 * @src: pointer to source dtb_extn_node_handle object
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_node_copy(dtb_extn_node_handle *dst, dtb_extn_node_handle *src);

/**
 * dtb_extn_node_cmp - compare 2 dtb_extn_node_handle_objects
 * @node_a: pointer to dtb_extn_node_handle object A
 * @node_b: pointer to dtb_extn_node_handle object B
 *
 * returns:
 *  0 if nodes match
 *  -DTB_ERR_NODE_DIFFERENT if nodes DO NOT match
 *  else error indicator, e.g. NULL PTR
 */
int dtb_extn_node_cmp(dtb_extn_node_handle *node_a, dtb_extn_node_handle *node_b);

/**
 * dtb_extn_get_phandle_node - return phandle dtb_extn_node_handle
 * @node: pointer to dtb_extn_node_handle object
 * @phandle: phandle reference in blob
 * @pnode: pointer to dtb_extn_node_handle for new phandle node
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_phandle_node(dtb_extn_node_handle *node, uint32_t phandle, dtb_extn_node_handle *pnode);

/**
 * dtb_extn_get_parent_node - return parent node dtb_extn_node_handle
 * @node: pointer to dtb_extn_node_handle object
 * @pnode: pointer to dtb_extn_node_handle for new parent node
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_parent_node(dtb_extn_node_handle *node, dtb_extn_node_handle *pnode);

/**
 * dtb_extn_get_blob_size - return size of blob in memory
 * @node: pointer to dtb_extn_node_handle object
 * @size: pointer to uint32 to hold DTB size (in bytes)
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_blob_size(dtb_extn_node_handle *node, uint32_t *size);

/**
 * dtb_extn_get_prop_size - return required buffer size for uint32 list
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @size: pointer to uint32 to hold buffer size (in bytes)
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_prop_size(dtb_extn_node_handle *node, const char *prop_name, uint32_t *size);

/**
 * dtb_extn_get_boolean_prop - return boolean property value
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @value: pointer to uint32 to hold property value
 *
 * Performance Note: if you are using this API in a loop or calling it repeatedly to pull
 *                   values from a single node you may want to use dtb_extn_get_prop_values_of_node() instead
 * Corner-Case Warning: DTB properties can have no value (QDTE reports this as empty).  
 *                      Underlying FdtLib API(s) do not treat this as an error
 *                      This API will return DTB_ERR_NOERROR and not modify input parameter
 * Recommendation to client: Use local sentinel value, e.g. -1 to initialize parameter before call 
 *                           and check value against this sentinel value after call
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_boolean_prop(dtb_extn_node_handle *node, const char *prop_name, uint32_t *value);

/**
 * dtb_extn_get_bool_prop - return boolean property value
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 *
 * The length for Boolean property in Device Tree Blob is 0x0.
 * returns: DTB_ERR_NOERROR (success) else error indicator
 *
 */
int dtb_extn_get_bool_prop(dtb_extn_node_handle *node, const char *prop_name);

/**
 * dtb_extn_get_uint8_prop - return uint8 property value
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @value: pointer to uint8 to hold property value
 *
 * Performance Note: if you are using this API in a loop or calling it repeatedly to pull
 *                   values from a single node you may want to use dtb_extn_get_prop_values_of_node() instead
 * Corner-Case Warning: DTB properties can have no value (QDTE reports this as empty).  
 *                      Underlying FdtLib API(s) do not treat this as an error
 *                      This API will return DTB_ERR_NOERROR and not modify input parameter
 * Recommendation to client: Use local sentinel value, e.g. -1 to initialize parameter before call 
 *                           and check value against this sentinel value after call
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_uint8_prop(dtb_extn_node_handle *node, const char *prop_name, uint8_t *value);

/**
 * dtb_extn_get_uint8_prop_list - return uint8 list property values
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @prop_list: buffer pointer to hold uint8 list values
 * @size: buffer size (in bytes)
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_uint8_prop_list(dtb_extn_node_handle *node, const char *prop_name, uint8_t *prop_list, uint32_t size);

/**
 * dtb_extn_get_uint8_prop_list_slice - return slice of uint8 list property values
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @prop_list: buffer pointer to hold uint8 list values
 * @index: starting index to extract
 * @count: number of values to extract
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_uint8_prop_list_slice(dtb_extn_node_handle *node, const char *prop_name, uint8_t *prop_list, uint32_t index, uint32_t count);

/**
 * dtb_extn_get_uint16_prop - return uint16 property value
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @value: pointer to uint16 to hold property value
 *
 * Performance Note: if you are using this API in a loop or calling it repeatedly to pull
 *                   values from a single node you may want to use dtb_extn_get_prop_values_of_node() instead
 * Corner-Case Warning: DTB properties can have no value (QDTE reports this as empty).  
 *                      Underlying FdtLib API(s) do not treat this as an error
 *                      This API will return DTB_ERR_NOERROR and not modify input parameter
 * Recommendation to client: Use local sentinel value, e.g. -1 to initialize parameter before call 
 *                           and check value against this sentinel value after call
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_uint16_prop(dtb_extn_node_handle *node, const char *prop_name, uint16_t *value);

/**
 * dtb_extn_get_uint16_prop_list - return uint16 list property values
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @prop_list: buffer pointer to hold uint16 list values
 * @size: buffer size (in bytes)
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_uint16_prop_list(dtb_extn_node_handle *node, const char *prop_name, uint16_t *prop_list, uint32_t size);

/**
 * dtb_extn_get_uint16_prop_list_slice - return slice of uint16 list property values
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @prop_list: buffer pointer to hold uint16 list values
 * @index: starting index to extract
 * @count: number of values to extract
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_uint16_prop_list_slice(dtb_extn_node_handle *node, const char *prop_name, uint16_t *prop_list, uint32_t index, uint32_t count);

/**
 * dtb_extn_get_uint32_prop - return uint32 property value
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @value: pointer to uint32 to hold property value
 *
 * Performance Note: if you are using this API in a loop or calling it repeatedly to pull
 *                   values from a single node you may want to use dtb_extn_get_prop_values_of_node() instead
 * Corner-Case Warning: DTB properties can have no value (QDTE reports this as empty).  
 *                      Underlying FdtLib API(s) do not treat this as an error
 *                      This API will return DTB_ERR_NOERROR and not modify input parameter
 * Recommendation to client: Use local sentinel value, e.g. -1 to initialize parameter before call 
 *                           and check value against this sentinel value after call
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_uint32_prop(dtb_extn_node_handle *node, const char *prop_name, uint32_t *value);

/**
 * dtb_extn_get_uint32_prop_list - return uint32 list property values
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @prop_list: buffer pointer to hold uint32 list values
 * @size: buffer size (in bytes)
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_uint32_prop_list(dtb_extn_node_handle *node, const char *prop_name, uint32_t *prop_list, uint32_t size);

/**
 * dtb_extn_get_uint32_prop_list_slice - return slice of uint32 list property values
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @prop_list: buffer pointer to hold uint32 list values
 * @index: starting index to extract
 * @count: number of values to extract
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_uint32_prop_list_slice(dtb_extn_node_handle *node, const char *prop_name, uint32_t *prop_list, uint32_t index, uint32_t count);

/**
 * dtb_extn_get_uint64_prop - return uint64 property value
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @value: pointer to uint64 to hold property value
 *
 * Performance Note: if you are using this API in a loop or calling it repeatedly to pull
 *                   values from a single node you may want to use dtb_extn_get_prop_values_of_node() instead
 * Corner-Case Warning: DTB properties can have no value (QDTE reports this as empty).  
 *                      Underlying FdtLib API(s) do not treat this as an error
 *                      This API will return DTB_ERR_NOERROR and not modify input parameter
 * Recommendation to client: Use local sentinel value, e.g. -1 to initialize parameter before call 
 *                           and check value against this sentinel value after call
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_uint64_prop(dtb_extn_node_handle *node, const char *prop_name, uint64_t *value);

/**
 * dtb_extn_get_uint64_prop_list - return uint64 list property values
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @prop_list: buffer pointer to hold uint64 list values
 * @size: buffer size (in bytes)
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_uint64_prop_list(dtb_extn_node_handle *node, const char *prop_name, uint64_t *prop_list, uint32_t size);

/**
 * dtb_extn_get_uint64_prop_list_slice - return slice of uint64 list property values
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @prop_list: buffer pointer to hold uint64 list values
 * @index: starting index to extract
 * @count: number of values to extract
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_uint64_prop_list_slice(dtb_extn_node_handle *node, const char *prop_name, uint64_t *prop_list, uint32_t index, uint32_t count);

/**
 * dtb_extn_get_string_prop_list - return string list property values
 * @node: pointer to dtb_extn_node_handle object
 * @prop_name: property name
 * @string_list: buffer pointer to hold string list values
 * @size: buffer size (in bytes)
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_string_prop_list(dtb_extn_node_handle *node, const char *prop_name, char *string_list, uint32_t size);

/**
 * dtb_extn_get_prop_values_size_of_node - return required buffer size to hold all properties of node
 * @node: pointer to dtb_extn_node_handle object
 * @size: pointer to uint32 to hold buffer size (in bytes)
 *
 * Performance Note: if you are using this API in a loop or calling it repeatedly to pull
 *                   values from a single node you may want to use dtb_extn_get_prop_values_of_node() instead
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_prop_values_size_of_node(dtb_extn_node_handle *node, uint32_t *size);

/**
 * dtb_extn_get_prop_values_of_node - return packed buffer of all properties of node
 * @node: pointer to dtb_extn_node_handle objsect
 * @format: It is a string representing the format of each property in a sequential manner.
 *          It is required for endiannes; string contains letters only from below mentioned 
 *          set of letters with their mentioned meaning.
 *                                  [b|B] = string/byte,
 *                                  [h|H] = half-word (16),
 *                                  [w|W] = word (32),
 *                                  [d|D] = double-word (64)
 *                                  [i|I] = ignore the property
 * @packed_prop_values: Buffer pointer to the mapped C structure to that of node properties. 
 *                      The structure passed must be packed by arranging the fields in descending 
 *                      order based on their size. Do not use Packing attribute or Pragma Packing.
 * @size: buffer size in bytes(Size of mapped C structure)
 *
 * Performance Impact: This is the best performing API when retrieving property values from a node which is exactly maped 
 *                     to a C struct (except compatible) and any error returned must be treated as hard/fatal error.
 *
 * Additional Rule (Best Approaches):
 * ->	C structure used for this API must have one to one mapping with the node properties listed in sequence.
 * ->	C structure used must be packed by arranging the data elements of structure in descending order based on their data type size. 
 *      Never use packing attributes or Pragma packing to pack the C structure. (.dtsi file must have followed this formatting for properties arrangement.)
 * ->	Must check the return code.
 * ->	When extracting few selected properties must pass i or I format type for other properties.
 * ->	The number of letters in the format argument string must be equal to the number of properties in the node.
 *
 * Limitation: This API should be used to extract those nodes which have only property element in them and no other sub-nodes.
 *
 * WARNING: This is a potentially dangerous API to use because the C struct has to be in perfect
 *          synchronicity with the DTB node layout.  If there is a deviation you can expect a bug!!
 *
 * returns:           0	                        Success (NO ERROR) 
 *          -DTB_ERR_NULLPTR (-1000)	        If any of the pointer argument is/are NULL
 *          -DTB_ERR_NILVALUE (-1003)	    Size of a property value is found to be 0
 *          -DTB_ERR_SDNULL (-1004)	        Failed to get the address of property value in DTB (Device Tree Blob)
 *          -DTB_ERR_TRUNCATED (-1001)	    The buffer size passed was less than the total properties size of the node
 *          -DTB_ERR_BADFORMAT (-1005)	    Passed format string contain any other letter mentioned in the argument's description
 *          - FDT_ERR_BADOFFSET (-4)	        When the passed offset is out-of-bounds, or points to an unsuitable part of DTB structure.
 *                                              This error is returned by the fdtLib function call used in this API.
 */
int dtb_extn_get_prop_values_of_node(dtb_extn_node_handle *node, char *format, void *packed_prop_values, uint32_t size);

/**
 * dtb_extn_get_prop_names_size_of_node - return required buffer size to hold all property names in node
 * @node: pointer to dtb_extn_node_handle object
 * @size: pointer to uint32 to hold buffer size (in bytes)
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_prop_names_size_of_node(dtb_extn_node_handle *node, uint32_t *size);

/**
 * dtb_extn_get_prop_names_of_node - return buffer of all property names in node
 * @node: pointer to dtb_extn_node_handle object
 * @prop_names: buffer pointer to hold all property names
 * @size: pointer to uint32 to hold buffer size (in bytes)
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_prop_names_of_node(dtb_extn_node_handle *node, char *prop_names, uint32_t size);

/**
 * dtb_extn_get_cache_of_subnodes - return cache of all subnodes of node
 * @node: pointer to dtb_extn_node_handle object
 * @cache: pointer to dtb_extn_node_handle array of size @count
 * @count: uint32 to hold count of subnodes
 * 
 * Performance Impact: This API is added specifically to address a
 *                     known performance issue.  When a node has sub-nodes
 *                     this API returns an array of dtb_extn_node_handles
 *                     with the DTB offset for each sub-node, so no string
 *                     lookup of the sub-node is required.
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_cache_of_subnodes(dtb_extn_node_handle *node, dtb_extn_node_handle *cache, uint32_t count);

/**
 * dtb_extn_get_count_of_subnodes - return count of all subnodes of node
 * @node: pointer to dtb_extn_node_handle object
 * @count: pointer to uint32 to hold count of subnodes
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_count_of_subnodes(dtb_extn_node_handle *node, uint32_t *count);

/**
 * dtb_extn_get_size_of_subnode_names - return size of subnode names
 * @node: pointer to dtb_extn_node_handle object
 * @names: pointer to uint32_t array to hold sizes
 * @count: uint32 to hold count of array items
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_size_of_subnode_names(dtb_extn_node_handle *node, uint32_t *names, uint32_t count);

/**
 * dtb_extn_get_subnode_names - return buffer of all subnode names
 * @node: pointer to dtb_extn_node_handle object
 * @prop_names: buffer pointer to hold all subnode names
 * @size: pointer to uint32 to hold buffer size (in bytes)
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_subnode_names(dtb_extn_node_handle *node, void *names, uint32_t size);

/**
 * dtb_extn_get_next_node_handle_for_compatible - return node offset w/ compatible string
 * @node: pointer to dtb_extn_node_handle object
 * @compatible: pointer to compatible string to search for
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_next_node_handle_for_compatible(dtb_extn_node_handle *node, const char *compatible);

/**
 * dtb_extn_get_reg - return specific reg entry
 * @node: pointer to dtb_extn_node_handle object
 * @reg_name:  NULL or name of index in range to return
 * @reg_index: index of range to return
 * @addr_code: indicate address size [-1..2]
 * @size_code: indicate cell size [-1..2]
 * @reg_paddr: (return) physical address
 * @reg_size:  (return) size of this region
 *
 * returns: DTB_ERR_NOERROR (success) else error indicator
 */
int dtb_extn_get_reg(dtb_extn_node_handle *node,
                           char *reg_name,
                            int  reg_index,
                            int  addr_code,
                            int  size_code,
                       uint64_t *reg_paddr,
                       uint64_t *reg_size);

/**
 * dtb_extn_get_name_index - return index of target
* @node: pointer to dtb_extn_node_handle object
* @pname: Name of string-list property
* @tname: Target name in string-list property
* @index: (return) index of target in list
*
* returns DTB_ERR_NOERROR (success) else error indicator
*/
int dtb_extn_get_name_index(dtb_extn_node_handle *node, const char *pname, char *tname, int *index);

/**
 * dtb_extn_creat_dtb_hash_table - creat a dtb hash table
 * @blob_id: current dtb blob id
 * @blob: current dtb blob address
 * note:it need extra memory store dtb hash_node ,each hash_node need 40 byte memory space
 * tatol need memory is (tatol node * 40)
 * returns: DTB_ERR_NOERROR (success) else error indicator
 *
 */
int dtb_extn_creat_dtb_hash_table (int blob_id, const void  *blob);

/*
 * DTB hash-context transfer across firmware phase boundaries.
 *
 * Only the root pointers (static variables inside node.c and blob.c) need to
 * cross a phase boundary; the linked-list nodes themselves stay in place.
 *
 * DTB_HASH_CTX_LEVELS and DTB_HASH_CTX_MAX_BLOB must match the compile-time
 * constants in DTBExtnLib_node.c (hash_table_level) and the blob table
 * (DTB_MAX_BLOB_ID).
 */
#define DTB_HASH_CTX_LEVELS    10
#define DTB_HASH_CTX_MAX_BLOB  5

typedef struct {
  void        *hash_table[DTB_HASH_CTX_LEVELS]; /* blob_list_node * per level */
  void        *phandle_cache_root;               /* phandle_to_node_cache *   */
  const void  *dtb_blob[DTB_HASH_CTX_MAX_BLOB]; /* dtb_blob[] from blob.c    */
} dtb_extn_hash_ctx;

/* Call after dtb_extn_creat_dtb_hash_table to snapshot static roots into ctx. */
void dtb_extn_export_hash_context (dtb_extn_hash_ctx *ctx);

/* Call before first dtb_extn_get_node_handle to restore static roots. */
void dtb_extn_import_hash_context (const dtb_extn_hash_ctx *ctx);

/* Call after dtb_extn_set_blob_handle to snapshot dtb_blob[] into ctx->dtb_blob[]. */
void dtb_extn_export_blob_context (dtb_extn_hash_ctx *ctx);

/* Call before first dtb_extn_init_root_handle_for_driver_by_id to restore dtb_blob[]. */
void dtb_extn_import_blob_context (const dtb_extn_hash_ctx *ctx);

#endif  /* DTBEXTNLIB_H_ */
