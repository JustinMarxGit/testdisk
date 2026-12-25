/*

    File: xfs.h

    Copyright (C) 2026 Salvor contributors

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

    Provenance: written in 2026 to replace a GPL-2.0-only header, so that
    TestDisk can be linked with LGPL-3.0-or-later libraries such as libewf.
    The previous header's text was not used: this one declares xfs.c's two
    functions, and the superblock is in xfs_struct.h.

 */
#ifndef _XFS_H
#define _XFS_H
#ifdef __cplusplus
extern "C" {
#endif
#include "xfs_struct.h"

int check_xfs(disk_t *disk_car, partition_t *partition, const int verbose);
int recover_xfs(const disk_t *disk_car, const struct xfs_sb *sb, partition_t *partition, const int verbose, const int dump_ind);

#ifdef __cplusplus
} /* closing brace for extern "C" */
#endif
#endif
