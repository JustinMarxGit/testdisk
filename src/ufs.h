/*

    File: ufs.h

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
    The previous header's text was not used. The superblock's layout, its
    place and the magic numbers come from FreeBSD's sys/ufs/ffs/fs.h
    (BSD-3-Clause, The Regents of the University of California), whose
    struct fs is 1376 bytes with fs_magic last. The names are those ufs.c,
    analyse.c, partnone.c and partsun.c use: one structure for UFS1 and
    UFS2, with the part where they differ in the union fs_u11.

 */
#ifndef _UFS_H
#define _UFS_H
#ifdef __cplusplus
extern "C" {
#endif

/* Where TestDisk looks for the superblock (UFS1's place; FreeBSD's newfs
 * puts UFS2's at 65536), and how much of it TestDisk reads: enough for
 * fs_magic, near the end of the 1376-byte structure. */
#define UFS_SBLOCK		8192
#define UFS_SUPERBLOCK_SIZE	2048

#define UFS_MAGIC		0x00011954	/* UFS1 */
#define UFS2_MAGIC		0x19540119	/* UFS2 */

/* The superblock, as stored. Either byte order is found: TestDisk tries
 * both (UP_UFS and UP_UFS_LE, UP_UFS2 and UP_UFS2_LE). */
struct ufs_super_block
{
  int32_t	fs_firstfield;		/* 0x000 */
  int32_t	fs_unused_1;		/* 0x004 */
  int32_t	fs_sblkno;		/* 0x008 superblock's place, in fragments */
  int32_t	fs_cblkno;		/* 0x00c */
  int32_t	fs_iblkno;		/* 0x010 */
  int32_t	fs_dblkno;		/* 0x014 */
  int32_t	fs_old_cgoffset;	/* 0x018 */
  int32_t	fs_old_cgmask;		/* 0x01c */
  int32_t	fs_old_time;		/* 0x020 */
  int32_t	fs_size;		/* 0x024 UFS1: fragments in the filesystem */
  int32_t	fs_dsize;		/* 0x028 UFS1: fragments for data */
  uint32_t	fs_ncg;			/* 0x02c cylinder groups */
  int32_t	fs_bsize;		/* 0x030 bytes per block */
  int32_t	fs_fsize;		/* 0x034 bytes per fragment */
  int32_t	fs_frag;		/* 0x038 fragments per block */
  int32_t	fs_minfree;		/* 0x03c */
  int32_t	fs_old_rotdelay;	/* 0x040 */
  int32_t	fs_old_rps;		/* 0x044 */
  int32_t	fs_bmask;		/* 0x048 */
  int32_t	fs_fmask;		/* 0x04c */
  int32_t	fs_bshift;		/* 0x050 */
  int32_t	fs_fshift;		/* 0x054 */
  int32_t	fs_maxcontig;		/* 0x058 */
  int32_t	fs_maxbpg;		/* 0x05c */
  int32_t	fs_fragshift;		/* 0x060 */
  int32_t	fs_fsbtodb;		/* 0x064 */
  int32_t	fs_sbsize;		/* 0x068 */
  int32_t	fs_spare1[2];		/* 0x06c */
  int32_t	fs_nindir;		/* 0x074 */
  uint32_t	fs_inopb;		/* 0x078 */
  int32_t	fs_old_nspf;		/* 0x07c */
  int32_t	fs_optim;		/* 0x080 */
  int32_t	fs_old_npsect;		/* 0x084 */
  int32_t	fs_old_interleave;	/* 0x088 */
  int32_t	fs_old_trackskew;	/* 0x08c */
  int32_t	fs_id[2];		/* 0x090 */
  int32_t	fs_old_csaddr;		/* 0x098 */
  int32_t	fs_cssize;		/* 0x09c */
  int32_t	fs_cgsize;		/* 0x0a0 */
  int32_t	fs_spare2;		/* 0x0a4 */
  int32_t	fs_old_nsect;		/* 0x0a8 */
  int32_t	fs_old_spc;		/* 0x0ac */
  int32_t	fs_old_ncyl;		/* 0x0b0 */
  int32_t	fs_old_cpg;		/* 0x0b4 */
  uint32_t	fs_ipg;			/* 0x0b8 inodes per group */
  int32_t	fs_fpg;			/* 0x0bc fragments per group */
  int32_t	fs_old_cstotal[4];	/* 0x0c0 directories, free blocks, inodes, fragments */
  int8_t	fs_fmod;		/* 0x0d0 */
  int8_t	fs_clean;		/* 0x0d1 */
  int8_t	fs_ronly;		/* 0x0d2 */
  int8_t	fs_old_flags;		/* 0x0d3 */
  union
  {
    struct
    {
      uint8_t	fs_fsmnt[512];		/* 0x0d4 where it was last mounted */
    } __attribute__ ((gcc_struct, __packed__)) fs_u1;
    struct
    {
      uint8_t	fs_fsmnt[468];		/* 0x0d4 where it was last mounted */
      uint8_t	fs_volname[32];		/* 0x2a8 */
      uint64_t	fs_swuid;		/* 0x2c8 */
      int32_t	fs_pad;			/* 0x2d0 */
      int32_t	fs_cgrotor;		/* 0x2d4 */
      uint8_t	fs_incore[128];		/* 0x2d8 in-memory pointers, nothing on disk */
      int32_t	fs_old_cpc;		/* 0x358 */
      int32_t	fs_maxbsize;		/* 0x35c */
      int64_t	fs_unrefs;		/* 0x360 */
      int64_t	fs_providersize;	/* 0x368 */
      int64_t	fs_metaspace;		/* 0x370 */
      uint64_t	fs_save_maxfilesize;	/* 0x378 */
      int64_t	fs_sparecon64[12];	/* 0x380 */
      int64_t	fs_sblockactualloc;	/* 0x3e0 byte offset of this copy */
      int64_t	fs_sblockloc;		/* 0x3e8 byte offset of the superblock */
      int64_t	fs_cstotal[8];		/* 0x3f0 summary counts */
      int64_t	fs_time;		/* 0x430 */
      int64_t	fs_size;		/* 0x438 UFS2: fragments in the filesystem */
      int64_t	fs_dsize;		/* 0x440 UFS2: fragments for data */
      int64_t	fs_csaddr;		/* 0x448 */
      int64_t	fs_pendingblocks;	/* 0x450 */
      uint32_t	fs_pendinginodes;	/* 0x458 */
    } __attribute__ ((gcc_struct, __packed__)) fs_u2;
  } fs_u11;
  uint32_t	fs_snapinum[20];	/* 0x45c */
  uint32_t	fs_avgfilesize;		/* 0x4ac */
  uint32_t	fs_avgfpdir;		/* 0x4b0 */
  uint32_t	fs_available_spare;	/* 0x4b4 */
  int64_t	fs_mtime;		/* 0x4b8 */
  int32_t	fs_sujfree;		/* 0x4c0 */
  int32_t	fs_sparecon32[21];	/* 0x4c4 */
  uint32_t	fs_ckhash;		/* 0x518 */
  uint32_t	fs_metackhash;		/* 0x51c */
  int32_t	fs_flags;		/* 0x520 */
  int32_t	fs_contigsumsize;	/* 0x524 */
  int32_t	fs_maxsymlinklen;	/* 0x528 */
  int32_t	fs_old_inodefmt;	/* 0x52c */
  uint64_t	fs_maxfilesize;		/* 0x530 */
  int64_t	fs_qbmask;		/* 0x538 */
  int64_t	fs_qfmask;		/* 0x540 */
  int32_t	fs_state;		/* 0x548 */
  int32_t	fs_old_postblformat;	/* 0x54c */
  int32_t	fs_old_nrpos;		/* 0x550 */
  int32_t	fs_spare5[2];		/* 0x554 */
  int32_t	fs_magic;		/* 0x55c UFS_MAGIC or UFS2_MAGIC */
} __attribute__ ((gcc_struct, __packed__));

/* FreeBSD's struct fs is 1376 bytes, with fs_magic at 0x55c. */
typedef char ufs_super_block_size_check[sizeof(struct ufs_super_block) == 1376 ? 1 : -1];

int check_ufs(disk_t *disk_car, partition_t *partition, const int verbose);
int recover_ufs(const disk_t *disk_car, const struct ufs_super_block *sb, partition_t *partition, const int verbose, const int dump_ind);

#ifdef __cplusplus
} /* closing brace for extern "C" */
#endif
#endif
