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

#include "internals.h"

/**
 * Blit a source picture on a destination picture.
 *
 * @param context Context in which to run the function.
 * @param vdest Destination picture data.
 * @param dest_format Format of the destination picture.
 * @param dest_width Width of the destination picture.
 * @param dest_height Height of the destination picture.
 * @param vsrc Source picture data.
 * @param src_format Format of the source picture.
 * @param src_width Width of the source picture.
 * @param src_height Height of the source picture.
 * @param y Y coordinate on the destination picture at which to blit the
 *          source picture.
 * @param x X coordinate on the destination picture at which to blit the
 *          source picture.
 * @return Error, or 0 if the operation was successful.
 */
CAHUTE_EXTERN(int)
cahute_blit_picture(
    cahute_context *context,
    void *vdest,
    int dest_format,
    int dest_width,
    int dest_height,
    void const *vsrc,
    int src_format,
    int src_width,
    int src_height,
    int y,
    int x
) {
    cahute_u8 *dest = vdest;
    cahute_u8 const *src = vsrc;
    int width = src_width, height = src_height;
    int off_x = 0, off_y = 0;
    int dy;

    if (y < 0) {
        height += y;
        off_y -= y;
        y = 0;
    }
    if (y + height > dest_height)
        height = dest_height - y;

    if (x < 0) {
        width += x;
        off_x -= x;
        x = 0;
    }
    if (x + width > dest_width)
        width = dest_width - x;

    if (width <= 0 || height <= 0)
        return CAHUTE_OK;

    if (dest_format != CAHUTE_PICTURE_PIXEL_RGB565
        || src_format != CAHUTE_PICTURE_PIXEL_RGB565) {
        CAHUTE_RETURN_IMPL(
            context,
            "Only TL R5G6B5 picture blit is supported."
        );
    }

    for (dy = 0; dy < height; dy++) {
        cahute_u8 *dest_line = &dest[((y + dy) * dest_width + x) * 2];
        cahute_u8 const *src_line =
            &src[((off_y + dy) * src_width + off_x) * 2];

        memcpy(dest_line, src_line, width * 2);
    }

    return CAHUTE_OK;
}
