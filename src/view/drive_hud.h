// Live vehicle speed HUD for the AllPlay viewer.
//
// The QtCar plugin publishes VAPI_vehicleSpeed (mph) converted to km/h as the
// X11 root property _ALLPLAY_SPEED_V1 (CARDINAL/32). This header samples a
// single root pixel to follow the CarPlay dark/light theme and renders a
// 78x156 km/h badge into the composed frame at (19, 193).
#ifndef ALLPLAY_DRIVE_HUD_H
#define ALLPLAY_DRIVE_HUD_H

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/extensions/Xrender.h>
#include <cairo-xlib.h>
#include <cairo.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "layout_protocol.h"

#define DRIVE_SPEED_W 78
#define DRIVE_SPEED_H 156
#define DRIVE_SPEED_X 19
#define DRIVE_SPEED_Y 193

typedef struct {
    Display *d;
    Window root, win;
    Atom speed_atom;
    int speed, speed_shown;
    bool light_theme, theme_shown;
    int64_t last_theme_us;
    Picture speed_picture;
} DriveHud;

static int64_t drive_hud_us(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
}

static unsigned drive_hud_mask_shift(unsigned long mask) {
    unsigned shift = 0;
    while (mask && !(mask & 1)) { mask >>= 1; ++shift; }
    return shift;
}

// Follow the CarPlay dark/light theme by sampling a pixel inside the CarPlay
// view itself (next to the badge, clear of its text). Bright backgrounds
// (299*R + 587*G + 114*B >= 129000) get dark text, dark ones get white text.
static int drive_hud_silent_error(Display *d, XErrorEvent *e) {
    (void)d;
    (void)e;
    return 0;
}

static void drive_hud_detect_theme(DriveHud *h) {
    if (!h->d || !h->win) return;
    int64_t now = drive_hud_us();
    if (now - h->last_theme_us < 500000) return;
    h->last_theme_us = now;
    // The viewer window can still be unmapped or smaller than the sample point
    // during cold start; XGetImage on such a drawable raises BadMatch and would
    // otherwise terminate the process. Ignore X errors for this probe only.
    XErrorHandler prev = XSetErrorHandler(drive_hud_silent_error);
    XWindowAttributes wa;
    bool ok = XGetWindowAttributes(h->d, h->win, &wa) == Success &&
              wa.map_state == IsViewable && wa.width > 130 && wa.height > 270;
    if (ok) {
        XImage *img = XGetImage(h->d, h->win, 130, 270, 1, 1, AllPlanes, ZPixmap);
        XSync(h->d, False);
        if (img) {
            unsigned long pixel = XGetPixel(img, 0, 0);
            unsigned rs = drive_hud_mask_shift(img->red_mask);
            unsigned gs = drive_hud_mask_shift(img->green_mask);
            unsigned bs = drive_hud_mask_shift(img->blue_mask);
            unsigned r = (unsigned)((pixel & img->red_mask) >> rs);
            unsigned g = (unsigned)((pixel & img->green_mask) >> gs);
            unsigned b = (unsigned)((pixel & img->blue_mask) >> bs);
            XDestroyImage(img);
            unsigned lum = 299 * r + 587 * g + 114 * b;
            h->light_theme = lum >= 129000;
        }
    } else {
        XSync(h->d, False);
    }
    XSetErrorHandler(prev);
}

static void drive_hud_poll(DriveHud *h) {
    if (!h->d) return;
    Atom actual = None;
    int format = 0;
    unsigned long items = 0, leftover = 0;
    unsigned char *data = NULL;
    int speed = -1;
    int rc = XGetWindowProperty(h->d, h->root, h->speed_atom, 0, 1, False,
                                XA_CARDINAL, &actual, &format, &items, &leftover, &data);
    if (rc == Success && data && format == 32 && items == 1) {
        unsigned long v = ((unsigned long *)data)[0];
        speed = v >= 401 ? 0 : (int)v;
    }
    if (data) XFree(data);
    if (speed != h->speed) {
        h->speed = speed;
        h->last_theme_us = 0;  // force a theme sample on speed change
    }
    drive_hud_detect_theme(h);
}

static Picture drive_hud_speed_picture(DriveHud *h) {
    if (!h->d) return None;
    if (h->speed_picture && h->speed_shown == h->speed &&
        h->theme_shown == h->light_theme)
        return h->speed_picture;
    if (h->speed < 0) return None;
    XRenderPictFormat *fmt = XRenderFindStandardFormat(h->d, PictStandardARGB32);
    if (!fmt) return None;
    Pixmap pix = XCreatePixmap(h->d, h->root, DRIVE_SPEED_W, DRIVE_SPEED_H, fmt->depth);
    cairo_surface_t *surf = cairo_xlib_surface_create_with_xrender_format(
        h->d, pix, DefaultScreenOfDisplay(h->d), fmt, DRIVE_SPEED_W, DRIVE_SPEED_H);
    cairo_t *c = cairo_create(surf);
    cairo_set_operator(c, CAIRO_OPERATOR_CLEAR);
    cairo_paint(c);
    cairo_set_operator(c, CAIRO_OPERATOR_OVER);

    char text[16];
    snprintf(text, sizeof text, "%d", h->speed);
    cairo_select_font_face(c, "Noto Sans CJK SC", CAIRO_FONT_SLANT_NORMAL,
                           CAIRO_FONT_WEIGHT_NORMAL);
    double size = 62;
    cairo_set_font_size(c, size);
    cairo_text_extents_t ext;
    cairo_text_extents(c, text, &ext);
    double dy = 0;
    if (ext.width > 72.0 && ext.width > 0) {
        int shrunk = (int)(4464.0 / ext.width);
        if (shrunk < 12) shrunk = 12;
        size = (double)shrunk;
        dy = (size - 62.0) * 0.35;
        cairo_set_font_size(c, size);
        cairo_text_extents(c, text, &ext);
    }
    if (h->light_theme)
        cairo_set_source_rgba(c, .04, .05, .07, .92);
    else
        cairo_set_source_rgb(c, 1, 1, 1);
    cairo_move_to(c, 39.0 - (ext.x_advance * .5 + ext.x_bearing), 93.0 + dy);
    cairo_show_text(c, text);

    cairo_set_font_size(c, 18);
    cairo_text_extents(c, "km/h", &ext);
    if (h->light_theme)
        cairo_set_source_rgba(c, .04, .05, .07, .62);
    else
        cairo_set_source_rgba(c, 1, 1, 1, .78);
    cairo_move_to(c, 39.0 - (ext.x_advance * .5 + ext.x_bearing), 123.0);
    cairo_show_text(c, "km/h");
    cairo_new_path(c);

    cairo_status_t status = cairo_status(c);
    cairo_destroy(c);
    cairo_surface_destroy(surf);
    if (h->speed_picture) XRenderFreePicture(h->d, h->speed_picture);
    h->speed_picture = None;
    if (status == CAIRO_STATUS_SUCCESS)
        h->speed_picture = XRenderCreatePicture(h->d, pix, fmt, 0, NULL);
    XFreePixmap(h->d, pix);
    h->speed_shown = h->speed;
    h->theme_shown = h->light_theme;
    return h->speed_picture;
}

static void drive_hud_open(DriveHud *h, Display *d, Window win) {
    memset(h, 0, sizeof *h);
    h->d = d;
    h->root = DefaultRootWindow(d);
    h->win = win;
    h->speed_atom = XInternAtom(d, ALLPLAY_SPEED_ATOM, False);
    h->speed = h->speed_shown = -1;
}

static void drive_hud_close(DriveHud *h) {
    if (h->speed_picture && h->d) XRenderFreePicture(h->d, h->speed_picture);
    memset(h, 0, sizeof *h);
}

#endif
