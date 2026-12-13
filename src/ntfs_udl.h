/*

    File: ntfs_udl.h

    Copyright (C) 2007 Christophe GRENIER <grenier@cgsecurity.org>
  
    This software is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.
  
    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.
  
    You should have received a copy of the GNU General Public License along
    with this program; if not, write the Free Software Foundation, Inc., 51
    Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.

 */
#ifndef _NTFS_UDL_H
#define _NTFS_UDL_H
#include "dir_common.h"
#ifdef __cplusplus
extern "C" {
#endif

/*@
  @ requires \valid(disk_car);
  @ requires valid_disk(disk_car);
  @ requires \valid_read(partition);
  @ requires \separated(disk_car, partition);
  @*/
int ntfs_undelete_part(disk_t *disk_car, const partition_t *partition, const int verbose, char **current_cmd);

/* For front ends without the text interface: NTFS undelete on a dir_data_t that
 * dir_partition_ntfs_init() opened.
 * ntfs_udl_scan() adds to dir_list each deleted file with data left to recover, one
 * entry per data stream, as ntfs_undelete_part() lists them; it reports progress and
 * can be stopped through ui_hooks (site "ntfs_udl.scan"). 0, or -1 when dir_data isn't
 * an NTFS volume, -2 when built without ntfs-3g/ntfsprogs.
 * ntfs_udl_undelete() writes every data stream of MFT record inode into dest, as
 * dest/parent/name (and name:stream), the way "allundelete" does; an existing file
 * is overwritten. 0, -1 on failure, -2 when built without ntfs-3g/ntfsprogs. */
int ntfs_udl_scan(dir_data_t *dir_data, file_info_t *dir_list);
int ntfs_udl_undelete(dir_data_t *dir_data, const uint64_t inode, const char *dest);

#ifdef __cplusplus
} /* closing brace for extern "C" */
#endif
#endif
