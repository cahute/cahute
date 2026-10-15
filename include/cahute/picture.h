/* ****************************************************************************
 * Copyright (C) 2024-2026 Thomas Touhey <thomas@touhey.fr>
 *
 * This software is governed by the CeCILL 2.1 license under French law and
 * abiding by the rules of distribution of free software. You can use, modify
 * and/or redistribute the software under the terms of the CeCILL 2.1 license
 * as circulated by CEA, CNRS and INRIA at the following
 * URL: https://cecill.info
 *
 * As a counterpart to the access to the source code and rights to copy, modify
 * and redistribute granted by the license, users are provided only with a
 * limited warranty and the software's author, the holder of the economic
 * rights, and the successive licensors have only limited liability.
 *
 * In this respect, the user's attention is drawn to the risks associated with
 * loading, using, modifying and/or developing or reproducing the software by
 * the user in light of its specific status of free software, that may mean
 * that it is complicated to manipulate, and that also therefore means that it
 * is reserved for developers and experienced professionals having in-depth
 * computer knowledge. Users are therefore encouraged to load and test the
 * software's suitability as regards their requirements in conditions enabling
 * the security of their systems and/or data to be ensured and, more generally,
 * to use and operate it in the same conditions as regards security.
 *
 * The fact that you are presently reading this means that you have had
 * knowledge of the CeCILL 2.1 license and that you accept its terms.
 * ************************************************************************* */

#ifndef CAHUTE_PICTURE_H
#define CAHUTE_PICTURE_H 1
#include "cdefs.h"

CAHUTE_BEGIN_NAMESPACE
CAHUTE_BEGIN_DECLS

CAHUTE_DECLARE_TYPE(cahute_frame)

/* Directions are three bits long:
 *   x..  Whether the primary axis is horizontal (vertical by default).
 *   .x.  Whether the primary / outer direction is reversed (bottom-to-top if
 *        primary is vertical, right-to-left if primary is horizontal).
 *   ..x  Whether the secondary / inner direction is reversed. */
#define CAHUTE_PICTURE_DIRECTION_TL 0 /* Top-to-bottom, left-to-right. */
#define CAHUTE_PICTURE_DIRECTION_TR 1 /* Top-to-bottom, right-to-left. */
#define CAHUTE_PICTURE_DIRECTION_BL 2 /* Bottom-to-top, left-to-right. */
#define CAHUTE_PICTURE_DIRECTION_BR 3 /* Bottom-to-top, right-to-left. */
#define CAHUTE_PICTURE_DIRECTION_LT 4 /* Left-to-right, top-to-bottom. */
#define CAHUTE_PICTURE_DIRECTION_LB 5 /* Left-to-right, bottom-to-top. */
#define CAHUTE_PICTURE_DIRECTION_RT 6 /* Right-to-left, top-to-bottom. */
#define CAHUTE_PICTURE_DIRECTION_RB 7 /* Right-to-left, bottom-to-top. */

/* We leave 8 bits for directions and tweaks just in case there are further
 * evolutions, so every pixel format is a multiple of 256 (2^8).
 *
 * Pixel formats are 3 bits for the family variant, and the rest for the family
 * itself, allowing each family to have 8 variants (up to 3 binary criteria).
 * These criteria are family-specific. */
#define CAHUTE__PICTURE_PIXELFAMILY_MONO1     2048
#define CAHUTE__PICTURE_PIXELFAMILY_MONO1X8   4096
#define CAHUTE__PICTURE_PIXELFAMILY_GRAYD     6144
#define CAHUTE__PICTURE_PIXELFAMILY_CUSTOMT   8192
#define CAHUTE__PICTURE_PIXELFAMILY_CUSTOMTX8 10240
#define CAHUTE__PICTURE_PIXELFAMILY_RGBX1111  12288
#define CAHUTE__PICTURE_PIXELFAMILY_RGB565    14336
#define CAHUTE__PICTURE_PIXELFAMILY_XRGB8888  16384

#define CAHUTE_PICTURE_PIXEL_MONO1P  (CAHUTE__PICTURE_PIXELFAMILY_MONO1)
#define CAHUTE_PICTURE_PIXEL_MONO1C  (CAHUTE__PICTURE_PIXELFAMILY_MONO1 | 256)
#define CAHUTE_PICTURE_PIXEL_MONOIP  (CAHUTE__PICTURE_PIXELFAMILY_MONO1 | 512)
#define CAHUTE_PICTURE_PIXEL_MONOIC  (CAHUTE__PICTURE_PIXELFAMILY_MONO1 | 768)
#define CAHUTE_PICTURE_PIXEL_MONO1PR (CAHUTE__PICTURE_PIXELFAMILY_MONO1 | 1024)
#define CAHUTE_PICTURE_PIXEL_MONO1CR (CAHUTE__PICTURE_PIXELFAMILY_MONO1 | 1280)
#define CAHUTE_PICTURE_PIXEL_MONOIPR (CAHUTE__PICTURE_PIXELFAMILY_MONO1 | 1536)
#define CAHUTE_PICTURE_PIXEL_MONOICR (CAHUTE__PICTURE_PIXELFAMILY_MONO1 | 1792)

#define CAHUTE_PICTURE_PIXEL_MONO1P8 (CAHUTE__PICTURE_PIXELFAMILY_MONO1X8)
#define CAHUTE_PICTURE_PIXEL_MONOIP8 \
    (CAHUTE__PICTURE_PIXELFAMILY_MONO1X8 | 256)
#define CAHUTE_PICTURE_PIXEL_MONO1P8R \
    (CAHUTE__PICTURE_PIXELFAMILY_MONO1X8 | 512)
#define CAHUTE_PICTURE_PIXEL_MONOIP8R \
    (CAHUTE__PICTURE_PIXELFAMILY_MONO1X8 | 768)

#define CAHUTE_PICTURE_PIXEL_GRAYDP (CAHUTE__PICTURE_PIXELFAMILY_GRAYD)
#define CAHUTE_PICTURE_PIXEL_GRAYDC (CAHUTE__PICTURE_PIXELFAMILY_GRAYD | 256)

#define CAHUTE_PICTURE_PIXEL_CUSTOMTP (CAHUTE__PICTURE_PIXELFAMILY_CUSTOMT)
#define CAHUTE_PICTURE_PIXEL_CUSTOMTC \
    (CAHUTE__PICTURE_PIXELFAMILY_CUSTOMT | 256)
#define CAHUTE_PICTURE_PIXEL_CUSTOMTPR \
    (CAHUTE__PICTURE_PIXELFAMILY_CUSTOMT | 512)
#define CAHUTE_PICTURE_PIXEL_CUSTOMTCR \
    (CAHUTE__PICTURE_PIXELFAMILY_CUSTOMT | 768)

#define CAHUTE_PICTURE_PIXEL_CUSTOMTP8 (CAHUTE__PICTURE_PIXELFAMILY_CUSTOMTX8)
#define CAHUTE_PICTURE_PIXEL_CUSTOMTP8R \
    (CAHUTE__PICTURE_PIXELFAMILY_CUSTOMTX8 | 256)

#define CAHUTE_PICTURE_PIXEL_RGBX1111P (CAHUTE__PICTURE_PIXELFAMILY_RGBX1111)
#define CAHUTE_PICTURE_PIXEL_RGBX1111C \
    (CAHUTE__PICTURE_PIXELFAMILY_RGBX1111 | 256)

#define CAHUTE_PICTURE_PIXEL_RGB565 (CAHUTE__PICTURE_PIXELFAMILY_RGB565)

#define CAHUTE_PICTURE_PIXEL_XRGB8888 (CAHUTE__PICTURE_PIXELFAMILY_XRGB8888)

struct cahute_frame {
    int cahute_frame_width;
    int cahute_frame_height;
    int cahute_frame_format;
    cahute_u8 const *cahute_frame_data;
};

CAHUTE_EXTERN(int)
cahute_get_picture_size(
    cahute_context CAHUTE_NNPTR(cahute__context),
    size_t *cahute__sizep,
    int cahute__format,
    int cahute__width,
    int cahute__height
) CAHUTE_NONNULL((1));

CAHUTE_EXTERN(int)
cahute_can_convert_picture(
    cahute_context CAHUTE_NNPTR(cahute__context),
    int cahute__dest_format,
    int cahute__src_format,
    int *cahute__checkp
) CAHUTE_NONNULL((1));

CAHUTE_EXTERN(int)
cahute_convert_picture(
    cahute_context CAHUTE_NNPTR(cahute__context),
    void *cahute__dest,
    int cahute__dest_format,
    void const *cahute__src,
    int cahute__src_format,
    int cahute__width,
    int cahute__height
) CAHUTE_NONNULL((1));

CAHUTE_EXTERN(int)
cahute_convert_picture_from_frame(
    cahute_context CAHUTE_NNPTR(cahute__context),
    void *cahute__dest,
    int cahute__dest_format,
    cahute_frame const *cahute__frame
) CAHUTE_NONNULL((1));

CAHUTE_EXTERN(int)
cahute_blit_picture(
    cahute_context CAHUTE_NNPTR(cahute__context),
    void *cahute__dest,
    int cahute__dest_format,
    int cahute__dest_width,
    int cahute__dest_height,
    void const *cahute__src,
    int cahute__src_format,
    int cahute__src_width,
    int cahute__src_height,
    int cahute__y,
    int cahute__x
) CAHUTE_NONNULL((1));

CAHUTE_END_DECLS
CAHUTE_END_NAMESPACE

#endif /* CAHUTE_PICTURE_H */
