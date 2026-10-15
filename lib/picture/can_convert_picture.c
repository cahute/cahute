/* ****************************************************************************
 * Copyright (C) 2026 Thomas Touhey <thomas@touhey.fr>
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
 * Check if we can convert a picture from a source to a destination format.
 *
 * @param context Context in which the function is run.
 * @param dest_format Format to use when writing picture data to the
 *        destination.
 * @param src_format Format to use when reading picture data from the source.
 * @param checkp Pointer to the boolean to set.
 * @return Cahute error, or 0 if successful.
 */
CAHUTE_EXTERN(int)
cahute_can_convert_picture(
    cahute_context *context,
    int dest_format,
    int src_format,
    int *checkp
) {
    int check = 0;

    if (dest_format & 248) {
        msg(context,
            ll_info,
            "Unsupported flags in destination format: 0x%08X",
            dest_format & 248);
        goto end;
    }

    if (src_format & 248) {
        msg(context,
            ll_info,
            "Unsupported flags in source format: 0x%08X",
            src_format & 248);
        goto end;
    }

    switch (dest_format & ~255) {
    case CAHUTE_PICTURE_PIXEL_XRGB8888:
    case CAHUTE_PICTURE_PIXEL_RGB565:
        break;

    default:
        goto end;
    }

    switch (src_format & ~255) {
    case CAHUTE_PICTURE_PIXEL_MONO1P:
    case CAHUTE_PICTURE_PIXEL_MONO1C:
    case CAHUTE_PICTURE_PIXEL_MONOIP:
    case CAHUTE_PICTURE_PIXEL_MONOIC:
    case CAHUTE_PICTURE_PIXEL_MONO1PR:
    case CAHUTE_PICTURE_PIXEL_MONO1CR:
    case CAHUTE_PICTURE_PIXEL_MONOIPR:
    case CAHUTE_PICTURE_PIXEL_MONOICR:

    case CAHUTE_PICTURE_PIXEL_MONO1P8:
    case CAHUTE_PICTURE_PIXEL_MONOIP8:
    case CAHUTE_PICTURE_PIXEL_MONO1P8R:
    case CAHUTE_PICTURE_PIXEL_MONOIP8R:

    case CAHUTE_PICTURE_PIXEL_GRAYDP:
    case CAHUTE_PICTURE_PIXEL_GRAYDC:

    case CAHUTE_PICTURE_PIXEL_CUSTOMTP:
    case CAHUTE_PICTURE_PIXEL_CUSTOMTC:
    case CAHUTE_PICTURE_PIXEL_CUSTOMTPR:
    case CAHUTE_PICTURE_PIXEL_CUSTOMTCR:

    case CAHUTE_PICTURE_PIXEL_CUSTOMTP8:
    case CAHUTE_PICTURE_PIXEL_CUSTOMTP8R:

    case CAHUTE_PICTURE_PIXEL_RGBX1111P:
    case CAHUTE_PICTURE_PIXEL_RGBX1111C:

    case CAHUTE_PICTURE_PIXEL_RGB565:

    case CAHUTE_PICTURE_PIXEL_XRGB8888:
        break;

    default:
        goto end;
    }

    check = 1;

end:
    if (checkp)
        *checkp = check;

    return CAHUTE_OK;
}
