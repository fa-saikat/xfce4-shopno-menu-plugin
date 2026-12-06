/*
 * Copyright (C) 2026 FA Saikat
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

/*
 * Opens the menu in a normal window, without the panel, so layout and CSS
 * changes can be tried without reinstalling the plugin. Settings are not
 * saved. Build with -Dpreview=true.
 */

#include "config.h"

#include <gtk/gtk.h>
#include <stdio.h>

#include "shopno-default-apps.h"
#include "shopno-menu-window.h"

static gboolean opt_blur = FALSE;
static gboolean opt_no_grab = FALSE;
static gboolean opt_no_recent = FALSE;
static gchar  **opt_pinned = NULL;
static gchar   *opt_size = NULL;
static gchar   *opt_icon_size = NULL;

static const GOptionEntry entries[] =
{
  { "blur", 0, 0, G_OPTION_ARG_NONE, &opt_blur, "Use the blur style", NULL },
  { "no-grab", 0, 0, G_OPTION_ARG_NONE, &opt_no_grab, "Do not grab the keyboard and pointer", NULL },
  { "no-recent", 0, 0, G_OPTION_ARG_NONE, &opt_no_recent, "Hide the recent apps row", NULL },
  { "size", 0, 0, G_OPTION_ARG_STRING, &opt_size, "Space the menu may use, as on a small screen", "WxH" },
  { "icon-size", 0, 0, G_OPTION_ARG_STRING, &opt_icon_size, "App icon size: small, medium or large", "SIZE" },
  { "pin", 0, 0, G_OPTION_ARG_STRING_ARRAY, &opt_pinned, "Pin a desktop id (repeatable)", "ID" },
  { NULL }
};



int
main (int    argc,
      char **argv)
{
  ShopnoMenuSettings *settings;
  GtkWidget          *window;
  GError             *error = NULL;
  gint                width = 0;
  gint                height = 0;

  if (!gtk_init_with_args (&argc, &argv, NULL, entries, NULL, &error))
    {
      g_printerr ("%s\n", error->message);
      g_error_free (error);
      return 1;
    }

  if (opt_size != NULL && sscanf (opt_size, "%dx%d", &width, &height) != 2)
    {
      g_printerr ("Invalid size \"%s\", expected WxH\n", opt_size);
      return 1;
    }

  settings = shopno_menu_settings_new ();
  g_object_set (settings,
                "enable-blur", opt_blur,
                "show-recent", !opt_no_recent,
                "icon-size", opt_icon_size,
                NULL);
  if (opt_pinned == NULL)
    opt_pinned = shopno_default_apps_get_pins ();
  shopno_menu_settings_set_pinned (settings, (const gchar * const *) opt_pinned);

  window = shopno_menu_window_new (settings);
  shopno_menu_window_set_grab_input (SHOPNO_MENU_WINDOW (window), !opt_no_grab);
  shopno_menu_window_set_size_limit (SHOPNO_MENU_WINDOW (window), width, height);
  g_signal_connect (window, "hide", G_CALLBACK (gtk_main_quit), NULL);

  shopno_menu_window_popup (SHOPNO_MENU_WINDOW (window), 100, 100);
  gtk_main ();

  gtk_widget_destroy (window);
  g_object_unref (settings);
  g_strfreev (opt_pinned);
  g_free (opt_size);
  g_free (opt_icon_size);

  return 0;
}
