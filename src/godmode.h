/*

    File: godmode.h

    Copyright (C) 1998-2004 Christophe GRENIER <grenier@cgsecurity.org>
  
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
#ifndef _GODMODE_H
#define _GODMODE_H
#ifdef __cplusplus
extern "C" {
#endif

typedef enum part_offset part_offset_t;

/*@
  @ requires \valid(disk_car);
  @ requires valid_disk(disk_car);
  @ requires valid_list_part(list_part_org);
  @ requires \separated(disk_car, list_part_org);
  @*/
int interface_recovery(disk_t *disk_car, const list_part_t *list_part_org, const int verbose, const int dump_ind, const int align, const int ask_part_order, const unsigned int expert, char **current_cmd);

/*@
  @ requires valid_list_part(list_part);
  @ requires valid_list_part(part_boot);
  @*/
void only_one_bootable( list_part_t *list_part, const list_part_t *part_boot);

/* For a front end other than the ncurses interface (ui_hooks.h).

   search_part: Quick Search (fast_mode 0) or Deeper Search (1, then 2), as
   interface_recovery runs it; list_part_org gives places to look first (the
   current partitions). Without ncurses it asks ui_stop_requested("godmode.search")
   as it goes: 1 stops (only the places still to look first are then tried), 2
   skips to the next of them, 3 jumps ahead 5% of the disk. It reports
   ui_progress("godmode.search", position, end) about once a second, and each
   partition found as ui_message("godmode.found", line), and those that end past
   the end of the disk as ui_message("godmode.beyond_end", line). current_cmd is
   only read by the ncurses interface. Returns the partitions found, all deleted. */
list_part_t *search_part(disk_t *disk_car, const list_part_t *list_part_org, const int verbose, const int dump_ind, const int fast_mode, char **current_cmd);

/* Rounds each partition's end up as interface_recovery does after a search (align
   to cylinder, or to 1 MiB for partitions that start on one). */
void align_structure(list_part_t *list_part, const disk_t *disk, const unsigned int align);

/* The list ask_write_partition_table writes: partitions not deleted, sorted, with
   the Intel extended partition made to fit the logical ones (as small as it can
   be, or as large with max_ext), in table order. *can_ask_minmax_ext is set when
   the two extended partitions differ (the E key). Free with part_free_list. */
list_part_t *partitions_to_write(disk_t *disk_car, const list_part_t *list_part_org, const int max_ext, const int verbose, int *can_ask_minmax_ext);

#ifdef __cplusplus
} /* closing brace for extern "C" */
#endif
#endif
