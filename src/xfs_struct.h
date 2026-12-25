/*

    File: xfs_struct.h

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
    The previous header's text was not used. The superblock's layout and
    the version numbers come from "XFS Algorithms & Data Structures", 3rd
    edition, chapter "Allocation Groups", section "Superblocks" (Silicon
    Graphics, CC BY-SA 3.0). The names are those xfs.c, file_xfs.c,
    analyse.c and partnone.c use.

 */
#ifndef _XFS_STRUCT_H
#define _XFS_STRUCT_H
#ifdef __cplusplus
extern "C" {
#endif

/* Bytes TestDisk reads to recognise XFS: one 512-byte sector holds the
 * first allocation group's superblock. */
#define XFS_SUPERBLOCK_SIZE	512

#define XFS_SB_MAGIC		0x58465342	/* "XFSB" */

/* The low four bits of sb_versionnum are the format's version; from 4 on,
 * the other bits are feature flags. */
#define XFS_SB_VERSION_NUMBITS	0x000f
#define XFS_SB_VERSION_1	1
#define XFS_SB_VERSION_2	2
#define XFS_SB_VERSION_3	3
#define XFS_SB_VERSION_4	4
#define XFS_SB_VERSION_5	5

/* Block, inode and block-count numbers, and extent lengths in blocks, as
 * stored on disk. */
typedef uint32_t xfs_agblock_t;
typedef uint32_t xfs_extlen_t;
typedef uint64_t xfs_dfsbno_t;
typedef uint64_t xfs_drfsbno_t;
typedef uint64_t xfs_ino_t;

/* The superblock, as stored: big-endian, except sb_crc. Fields up to
 * sb_bad_features2 are in every version; the rest only in version 5. */
struct xfs_sb
{
  uint32_t	sb_magicnum;		/* 0x00 XFS_SB_MAGIC */
  uint32_t	sb_blocksize;		/* 0x04 bytes per block */
  uint64_t	sb_dblocks;		/* 0x08 blocks for data */
  uint64_t	sb_rblocks;		/* 0x10 blocks for the realtime device */
  uint64_t	sb_rextents;		/* 0x18 realtime extents */
  unsigned char	sb_uuid[16];		/* 0x20 */
  uint64_t	sb_logstart;		/* 0x30 first block of an internal log */
  uint64_t	sb_rootino;		/* 0x38 root folder's inode */
  uint64_t	sb_rbmino;		/* 0x40 realtime bitmap's inode */
  uint64_t	sb_rsumino;		/* 0x48 realtime summary's inode */
  uint32_t	sb_rextsize;		/* 0x50 */
  uint32_t	sb_agblocks;		/* 0x54 blocks per allocation group */
  uint32_t	sb_agcount;		/* 0x58 allocation groups */
  uint32_t	sb_rbmblocks;		/* 0x5c */
  uint32_t	sb_logblocks;		/* 0x60 */
  uint16_t	sb_versionnum;		/* 0x64 version and feature flags */
  uint16_t	sb_sectsize;		/* 0x66 bytes per sector */
  uint16_t	sb_inodesize;		/* 0x68 bytes per inode */
  uint16_t	sb_inopblock;		/* 0x6a inodes per block */
  char		sb_fname[12];		/* 0x6c label, not always ended by a zero */
  uint8_t	sb_blocklog;		/* 0x78 log2 of sb_blocksize */
  uint8_t	sb_sectlog;		/* 0x79 log2 of sb_sectsize */
  uint8_t	sb_inodelog;		/* 0x7a log2 of sb_inodesize */
  uint8_t	sb_inopblog;		/* 0x7b */
  uint8_t	sb_agblklog;		/* 0x7c */
  uint8_t	sb_rextslog;		/* 0x7d */
  uint8_t	sb_inprogress;		/* 0x7e set while mkfs runs */
  uint8_t	sb_imax_pct;		/* 0x7f */
  uint64_t	sb_icount;		/* 0x80 */
  uint64_t	sb_ifree;		/* 0x88 */
  uint64_t	sb_fdblocks;		/* 0x90 */
  uint64_t	sb_frextents;		/* 0x98 */
  uint64_t	sb_uquotino;		/* 0xa0 */
  uint64_t	sb_gquotino;		/* 0xa8 */
  uint16_t	sb_qflags;		/* 0xb0 */
  uint8_t	sb_flags;		/* 0xb2 */
  uint8_t	sb_shared_vn;		/* 0xb3 */
  uint32_t	sb_inoalignmt;		/* 0xb4 */
  uint32_t	sb_unit;		/* 0xb8 */
  uint32_t	sb_width;		/* 0xbc */
  uint8_t	sb_dirblklog;		/* 0xc0 */
  uint8_t	sb_logsectlog;		/* 0xc1 */
  uint16_t	sb_logsectsize;		/* 0xc2 */
  uint32_t	sb_logsunit;		/* 0xc4 */
  uint32_t	sb_features2;		/* 0xc8 */
  uint32_t	sb_bad_features2;	/* 0xcc */
  /* version 5 */
  uint32_t	sb_features_compat;	/* 0xd0 */
  uint32_t	sb_features_ro_compat;	/* 0xd4 */
  uint32_t	sb_features_incompat;	/* 0xd8 */
  uint32_t	sb_features_log_incompat; /* 0xdc */
  uint32_t	sb_crc;			/* 0xe0 little-endian */
  uint32_t	sb_spino_align;		/* 0xe4 */
  uint64_t	sb_pquotino;		/* 0xe8 */
  uint64_t	sb_lsn;			/* 0xf0 */
  unsigned char	sb_meta_uuid[16];	/* 0xf8 */
} __attribute__ ((gcc_struct, __packed__));

/* 264 bytes in version 5, ending with sb_meta_uuid. */
typedef char xfs_sb_size_check[sizeof(struct xfs_sb) == 264 ? 1 : -1];

#ifdef __cplusplus
} /* closing brace for extern "C" */
#endif
#endif
