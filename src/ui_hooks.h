/*

    File: ui_hooks.h

    Copyright (C) 2026 Justin Marx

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
#ifndef _UI_HOOKS_H
#define _UI_HOOKS_H
#ifdef __cplusplus
extern "C" {
#endif

/*
 * Questions, progress, stop requests and messages for a front end other than
 * the ncurses interface: a graphical program, or a scripted run that must
 * never be answered for.
 *
 * Each place that would ask, show progress, look for a key press or show a
 * message calls one of the ui_* functions below with a site name such as
 * "dimage.append". Until a front end installs hooks, they behave exactly as
 * the code did before: ui_ask asks through ncurses when TestDisk is built
 * with it and otherwise returns the answer the code used to assume,
 * ui_progress does nothing, ui_stop_requested returns 0, ui_message,
 * ui_partition_found and ui_menu do nothing (display_message has already
 * logged the text), and ui_number asks through ncurses when built with it and
 * otherwise returns the value it was given.
 *
 * Needs "types.h" (uint64_t) first, like the other headers.
 */
struct param_disk_struct;
struct partition_struct;

struct ui_hooks
{
  /* A yes/no question: return 1 for yes, 0 for no. */
  int (*ask)(const char *site, const char *question);
  /* How far a long operation is, in its own unit (bytes for dimage.copy). */
  void (*progress)(const char *site, uint64_t done, uint64_t total);
  /* Return non-zero to stop the operation, as the Stop key would. */
  int (*stop_requested)(const char *site);
  /* A message the ncurses interface shows in a window. */
  void (*message)(const char *site, const char *text);
  /* A partition a search has just found (godmode.found), as a front end would list
     it; the text of the same find goes to message. Valid only during the call. */
  void (*partition_found)(const char *site, const struct param_disk_struct *disk,
      const struct partition_struct *partition);
  /* The choices a menu offers now, as the letters of its keys ("DOBRL" for a boot
     sector's Dump, Org. BS, Backup BS, Rebuild BS and List), so a front end can
     offer the same ones. A command TestDisk is given must still be one of them. */
  void (*menu)(const char *site, const char *options);
  /* A number the ncurses interface asks for, such as Expert mode's cluster size when
     a boot sector is rebuilt. value is what TestDisk found, or would use; return the
     number to use. min and max are its limits (equal when it has none): a number
     outside them is taken as value, as ask_number does. */
  uint64_t (*number)(const char *site, const char *question, uint64_t value,
      uint64_t min, uint64_t max);
};

/* Any callback may be NULL. hooks must stay valid until replaced; NULL puts
   the defaults back. */
void ui_hooks_set(const struct ui_hooks *hooks);

int ui_ask(const char *site, const int answer_without_ui, const char *format, ...) __attribute__((format(printf, 3, 4)));
void ui_progress(const char *site, const uint64_t done, const uint64_t total);
int ui_stop_requested(const char *site);
void ui_message(const char *site, const char *text);
void ui_partition_found(const char *site, const struct param_disk_struct *disk,
    const struct partition_struct *partition);
void ui_menu(const char *site, const char *options);
uint64_t ui_number(const char *site, const uint64_t value, const uint64_t min, const uint64_t max,
    const char *format, ...) __attribute__((format(printf, 5, 6)));

#ifdef __cplusplus
} /* closing brace for extern "C" */
#endif
#endif
