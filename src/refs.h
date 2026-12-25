/*

    File: refs.h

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
    The previous header's text was not used. The layout of the ReFS volume
    header comes from the libfsrefs project's description of the format
    ("Resilient File System (ReFS)", Joachim Metz). The names are those
    refs.c, analyse.c, partgpt.c and partnone.c use.

 */
#ifndef _REFS_H
#define _REFS_H
#ifdef __cplusplus
extern "C" {
#endif

/* Bytes TestDisk reads to recognise ReFS: the volume header, at the start
 * of the volume. */
#define ReFS_BS_SIZE 0x200

/* The ReFS volume header. Numbers are little-endian; the two signatures
 * are compared as big-endian words ("ReFS" and "FSRS"). */
struct ReFS_boot_sector
{
  uint8_t	jump[3];		/* 0x00 */
  uint32_t	fsname;			/* 0x03 "ReFS", then 4 zero bytes */
  uint8_t	fsname_zero[4];		/* 0x07 */
  uint8_t	reserved1[5];		/* 0x0b */
  uint32_t	identifier;		/* 0x10 "FSRS" */
  uint16_t	identifier_size;	/* 0x14 */
  uint16_t	identifier_checksum;	/* 0x16 */
  uint64_t	sectors;		/* 0x18 sectors in the volume */
  uint32_t	sector_size;		/* 0x20 bytes per sector */
  uint32_t	cluster_sectors;	/* 0x24 sectors per cluster */
  uint8_t	version_major;		/* 0x28 */
  uint8_t	version_minor;		/* 0x29 */
  uint8_t	reserved2[14];		/* 0x2a */
  uint64_t	serial;			/* 0x38 volume serial number */
  uint64_t	container_size;		/* 0x40 */
} __attribute__ ((gcc_struct, __packed__));

/* The fields known end at 0x48; the rest of the 512 bytes are empty. */
typedef char ReFS_boot_sector_size_check[sizeof(struct ReFS_boot_sector) == 0x48 ? 1 : -1];

int check_ReFS(disk_t *disk, partition_t *partition);
int recover_ReFS(const disk_t *disk, const struct ReFS_boot_sector *refs_header, partition_t *partition);

#ifdef __cplusplus
} /* closing brace for extern "C" */
#endif
#endif
