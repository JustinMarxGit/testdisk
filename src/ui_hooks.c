/*

    File: ui_hooks.c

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
#ifdef HAVE_CONFIG_H
#include <config.h>
#endif
#include <stdarg.h>
#include <stdio.h>
#include "types.h"
#include "common.h"
#ifdef HAVE_NCURSES
#include "intrfn.h"
#endif
#include "ui_hooks.h"

static const struct ui_hooks *ui_hooks_current=NULL;

void ui_hooks_set(const struct ui_hooks *hooks)
{
  ui_hooks_current=hooks;
}

int ui_ask(const char *site, const int answer_without_ui, const char *format, ...)
{
  char question[1024];
  va_list ap;
  va_start(ap, format);
  vsnprintf(question, sizeof(question), format, ap);
  va_end(ap);
  if(ui_hooks_current!=NULL && ui_hooks_current->ask!=NULL)
    return ui_hooks_current->ask(site, question);
#ifdef HAVE_NCURSES
  (void)answer_without_ui;
  return ask_confirmation("%s", question);
#else
  return answer_without_ui;
#endif
}

void ui_progress(const char *site, const uint64_t done, const uint64_t total)
{
  if(ui_hooks_current!=NULL && ui_hooks_current->progress!=NULL)
    ui_hooks_current->progress(site, done, total);
}

int ui_stop_requested(const char *site)
{
  if(ui_hooks_current!=NULL && ui_hooks_current->stop_requested!=NULL)
    return ui_hooks_current->stop_requested(site);
  return 0;
}

void ui_message(const char *site, const char *text)
{
  if(ui_hooks_current!=NULL && ui_hooks_current->message!=NULL)
    ui_hooks_current->message(site, text);
}

void ui_partition_found(const char *site, const struct param_disk_struct *disk,
    const struct partition_struct *partition)
{
  if(ui_hooks_current!=NULL && ui_hooks_current->partition_found!=NULL)
    ui_hooks_current->partition_found(site, disk, partition);
}

void ui_menu(const char *site, const char *options)
{
  if(ui_hooks_current!=NULL && ui_hooks_current->menu!=NULL)
    ui_hooks_current->menu(site, options);
}

uint64_t ui_number(const char *site, const uint64_t value, const uint64_t min, const uint64_t max,
    const char *format, ...)
{
  char question[1024];
  va_list ap;
  va_start(ap, format);
  vsnprintf(question, sizeof(question), format, ap);
  va_end(ap);
  if(ui_hooks_current!=NULL && ui_hooks_current->number!=NULL)
  {
    const uint64_t answer=ui_hooks_current->number(site, question, value, min, max);
    if(min==max || (answer>=min && answer<=max))
      return answer;
    return value;
  }
#ifdef HAVE_NCURSES
  return ask_number(value, min, max, "%s", question);
#else
  return value;
#endif
}
