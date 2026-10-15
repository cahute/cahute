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

#define MONO_ROW_SIZE(D) (((D) >> 3) + !!((D) & 7))

/**
 * Get the size of a picture.
 *
 * @param context Context in which the function is run.
 * @param sizep Pointer to the size to set.
 * @param format Format of the image.
 * @param width Picture width.
 * @param height Picture height.
 * @return Cahute error, or 0 if successful.
 */
CAHUTE_EXTERN(int)
cahute_get_picture_size(
    cahute_context *context,
    size_t *sizep,
    int format,
    int width,
    int height
) {
    size_t size;
    int dim;

    switch (format & ~255) {
    case CAHUTE_PICTURE_PIXEL_MONO1P:
    case CAHUTE_PICTURE_PIXEL_MONOIP:
    case CAHUTE_PICTURE_PIXEL_MONO1PR:
    case CAHUTE_PICTURE_PIXEL_MONOIPR:
        size = (~format & 4) ? height * MONO_ROW_SIZE(width)
                             : width * MONO_ROW_SIZE(height);
        break;

    case CAHUTE_PICTURE_PIXEL_MONO1P8:
    case CAHUTE_PICTURE_PIXEL_MONOIP8:
    case CAHUTE_PICTURE_PIXEL_MONO1P8R:
    case CAHUTE_PICTURE_PIXEL_MONOIP8R:
        size = (~format & 4) ? width * MONO_ROW_SIZE(height)
                             : height * MONO_ROW_SIZE(width);
        break;

    case CAHUTE_PICTURE_PIXEL_MONO1C:
    case CAHUTE_PICTURE_PIXEL_MONOIC:
    case CAHUTE_PICTURE_PIXEL_MONO1CR:
    case CAHUTE_PICTURE_PIXEL_MONOICR:
        dim = width * height;
        size = MONO_ROW_SIZE(dim);
        break;

    case CAHUTE_PICTURE_PIXEL_GRAYDP:
        size = 2
               * ((~format & 4) ? height * MONO_ROW_SIZE(width)
                                : width * MONO_ROW_SIZE(height));
        break;

    case CAHUTE_PICTURE_PIXEL_GRAYDC:
        dim = width * height;
        size = 2 * MONO_ROW_SIZE(dim);
        break;

    case CAHUTE_PICTURE_PIXEL_CUSTOMTP:
    case CAHUTE_PICTURE_PIXEL_CUSTOMTPR:
        /* 3 color prefixes, 2 checksum + 0x3A marker = 7 */
        size = 7
               + 3
                     * ((~format & 4) ? height * MONO_ROW_SIZE(width)
                                      : width * MONO_ROW_SIZE(height));
        break;

    case CAHUTE_PICTURE_PIXEL_CUSTOMTC:
    case CAHUTE_PICTURE_PIXEL_CUSTOMTCR:
        /* 3 color prefixes, 2 checksum + 0x3A marker = 7 */
        dim = width * height;
        size = 7 + 3 * MONO_ROW_SIZE(dim);
        break;

    case CAHUTE_PICTURE_PIXEL_CUSTOMTP8:
    case CAHUTE_PICTURE_PIXEL_CUSTOMTP8R:
        /* 3 color prefixes, 2 checksum + 0x3A marker = 7 */
        size = 7
               + 3
                     * ((~format & 4) ? width * MONO_ROW_SIZE(height)
                                      : height * MONO_ROW_SIZE(width));
        break;

    case CAHUTE_PICTURE_PIXEL_RGBX1111P:
        size = (~format & 4) ? ((width >> 1) + (width & 1)) * height
                             : ((height >> 1) + (height & 1)) * width;
        break;

    case CAHUTE_PICTURE_PIXEL_RGBX1111C:
        dim = width * height;
        size = (dim >> 1) + (dim & 1);
        break;

    case CAHUTE_PICTURE_PIXEL_RGB565:
        size = width * height * 2;
        break;

    case CAHUTE_PICTURE_PIXEL_XRGB8888:
        size = width * height * 4;
        break;

    default:
        msg(context,
            ll_warn,
            "No picture size computation algorithm for picture format 0x%03X.",
            format);
        CAHUTE_RETURN_IMPL(context, "Could not compute the picture size.");
    }

    if (sizep)
        *sizep = size;
    return CAHUTE_OK;
}
