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

/* Colors for dual 1-bit gray pictures, by index obtained from both bits.
 * Note that this component is repeated for red, blue and green. */
CAHUTE_LOCAL_DATA(int) colors_1p_dual_b[] = {0xFF, 0xAA, 0x77, 0x00};

/* Colors for triple 1-bit pictures, depending on which bit is set. */
CAHUTE_LOCAL_DATA(int)
colors_customt_r[16] = {
    0xFF,
    0x00,
    0x00,
    0x00,
    0xFF,
    0xFF,
    0xFF,
    0xFF,
    0x00,
    0x00,
    0x00,
    0x00,
    0xFF,
    0xFF,
    0xFF,
    0x00
};
CAHUTE_LOCAL_DATA(int)
colors_customt_g[16] = {
    0xFF,
    0x00,
    0x80,
    0x80,
    0x00,
    0x00,
    0x80,
    0x80,
    0x00,
    0x00,
    0x80,
    0x80,
    0x00,
    0x00,
    0x80,
    0x00
};
CAHUTE_LOCAL_DATA(int)
colors_customt_b[16] = {
    0xFF,
    0xFF,
    0x00,
    0xFF,
    0x00,
    0xFF,
    0x00,
    0xFF,
    0x00,
    0xFF,
    0x00,
    0xFF,
    0x00,
    0xFF,
    0x00,
    0x00
};

/* Flags for pixel writers:
 *   FLIP_AXIS: flip the outer/inner from the source picture.
 *   FLIP_OUTER: flip the outer axis from the source picture.
 *   FLIP_INNER: flip the inner axis from the source picture. */
#define DWFLAG_FLIP_AXIS  4
#define DWFLAG_FLIP_OUTER 2
#define DWFLAG_FLIP_INNER 1

/* Destination pixel writers. */
#define DW_XRGB8888 1
#define DW_RGB565   2

/**
 * Destination pixel writer state for byte-level pixel formats.
 *
 * @property dest Current destination pointer.
 * @property eoil End of inner loop bonus, in pixels.
 * @property eool End of outer loop bonus, in pixels.
 */
struct cahute_pixel_byte_writer_state {
    cahute_u8 *dest;
    int eoil;
    int eool;
};

/**
 * Destination pixel writer state detail, depending on the type.
 *
 * @property byte State for DW_XRGB8888.
 */
union cahute_pixel_writer_state_detail {
    struct cahute_pixel_byte_writer_state byte;
};

/**
 * Destination pixel writer state.
 *
 * @property type Pixel writer type.
 * @property detail Iterator details.
 */
struct cahute_pixel_writer_state {
    int type;
    union cahute_pixel_writer_state_detail detail;
};

/* Source picture pixel iterators. */
#define SI_MONO1P  1
#define SI_MONO1PR 2
#define SI_MONO1C  3
#define SI_MONO1CR 4

#define SI_MONO1P8  5
#define SI_MONO1P8R 6

#define SI_GRAYDP 9
#define SI_GRAYDC 10

#define SI_CUSTOMTP  11
#define SI_CUSTOMTPR 12
#define SI_CUSTOMTC  13
#define SI_CUSTOMTCR 14

#define SI_CUSTOMTP8  15
#define SI_CUSTOMTP8R 16

#define SI_RGBX1111P 19
#define SI_RGBX1111C 20

#define SI_RGB565 21

#define SI_XRGB8888 22

/**
 * Source picture pixel iterator state for MONO1P, MONO1PR, MONO1C, MONO1CR.
 *
 * @property src Source.
 * @property mask Current mask.
 * @property xor_mask XOR mask.
 */
struct cahute_pixel_mono1_iterator_state {
    cahute_u8 const *src;
    int mask;
    int xor_mask;
};

/**
 * Source picture pixel iterator state for MONO1P8, MONO1P8R.
 *
 * @property src Source.
 * @property mask Current mask.
 * @property xor_mask XOR mask.
 */
struct cahute_pixel_mono1x8_iterator_state {
    cahute_u8 const *src;
    int mask;
    int xor_mask;
};

/**
 * Source picture pixel iterator state for GRAYDP, GRAYDC.
 *
 * @property src1 Source frame 1.
 * @property src2 Source frame 2.
 * @property mask Current mask.
 */
struct cahute_pixel_grayd_iterator_state {
    cahute_u8 const *src1;
    cahute_u8 const *src2;
    int mask;
};

/**
 * Source picture pixel iterator state for CUSTOMTP, CUSTOMTC, CUSTOMTPR,
 * CUSTOMTCR.
 *
 * @property src1 Source sheet 1.
 * @property src2 Source sheet 2.
 * @property src3 Source sheet 3.
 * @property mask Current mask.
 * @property code1 Code of sheet 1.
 * @property code2 Code of sheet 2.
 * @property code3 Code of sheet 3.
 */
struct cahute_pixel_customt_iterator_state {
    cahute_u8 const *src1;
    cahute_u8 const *src2;
    cahute_u8 const *src3;
    int mask;
    int code1;
    int code2;
    int code3;
};

/**
 * Source picture pixel iterator state for RGBX1111P, RGBX1111C.
 *
 * @property src Source buffer.
 * @property mask Mask.
 */
struct cahute_pixel_rgbx1111_iterator_state {
    cahute_u8 const *src;
    int mask;
};

/**
 * Source picture pixel iterator state for byte-level iterators, including
 * RGB565 and XRGB8888.
 *
 * @property src Source buffer.
 */
struct cahute_pixel_byte_iterator_state {
    cahute_u8 const *src;
};

/**
 * Source picture pixel iterator state detail, depending on the type.
 */
union cahute_pixel_iterator_state_detail {
    struct cahute_pixel_mono1_iterator_state mono1;
    struct cahute_pixel_mono1x8_iterator_state mono1x8;
    struct cahute_pixel_grayd_iterator_state grayd;
    struct cahute_pixel_customt_iterator_state customt;
    struct cahute_pixel_rgbx1111_iterator_state rgbx1111;
    struct cahute_pixel_byte_iterator_state byte;
};

/**
 * Source picture pixel iterator.
 *
 * @property type Pixel iterator type.
 * @property detail Iterator details.
 */
struct cahute_pixel_iterator_state {
    int type;
    union cahute_pixel_iterator_state_detail detail;
};

/**
 * Convert a picture from a source to a destination format.
 *
 * @param context Context in which the function is run.
 * @param dest_uncasted Destination picture data, uncasted.
 * @param dest_format Format to use when writing picture data to the
 *        destination.
 * @param src_uncasted Source picture data, uncasted.
 * @param src_format Format to use when reading picture data from the source.
 * @param width Picture width.
 * @param height Picture height.
 * @return Cahute error, or 0 if successful.
 */
CAHUTE_EXTERN(int)
cahute_convert_picture(
    cahute_context *context,
    void *dest_uncasted,
    int dest_format,
    void const *src_uncasted,
    int src_format,
    int width,
    int height
) {
    int src_outer_size, src_inner_size;
    int src_outer_left, src_inner_left;
    int dest_inner_size, dest_inner_left;
    unsigned long dest_flags;
    struct cahute_pixel_iterator_state si;
    struct cahute_pixel_writer_state dw;

    if (width <= 0 || height <= 0) {
        msg(context,
            ll_info,
            "Provided (height, width) are (%d, %d).",
            height,
            width);
        CAHUTE_RETURN_IMPL(context, "Invalid picture dimensions");
    }

    if (dest_format & 248) {
        msg(context,
            ll_info,
            "Unsupported flags in destination format are: 0x%08X",
            dest_format & 248);
        CAHUTE_RETURN_IMPL(context, "Unsupported flags in destination format");
    }

    if (src_format & 248) {
        msg(context,
            ll_info,
            "Unsupported flags are source format: 0x%08X",
            src_format & 248);
        CAHUTE_RETURN_IMPL(context, "Unsupported flags in source format");
    }

    if (src_format & 4) {
        src_outer_size = width;
        src_inner_size = height;
    } else {
        src_outer_size = height;
        src_inner_size = width;
    }

    /* Initialize destination format writing from source reading. */
    dest_flags = (src_format ^ dest_format) & 4;

    if (dest_flags & DWFLAG_FLIP_AXIS) {
        dest_flags |= (src_format ^ (dest_format << 1)) & 2;
        dest_flags |= (src_format ^ (dest_format >> 1)) & 1;
    } else
        dest_flags |= (src_format ^ dest_format) & 3;

    dest_inner_size = src_inner_size;
    dest_inner_left = dest_inner_size;

    switch (dest_format & ~255) {
    case CAHUTE_PICTURE_PIXEL_XRGB8888:
    case CAHUTE_PICTURE_PIXEL_RGB565: {
        size_t dest_ini_offset = 0;
        int bpp;

        switch (dest_format & ~255) {
        case CAHUTE_PICTURE_PIXEL_XRGB8888:
            dw.type = DW_XRGB8888;
            bpp = 4;
            break;

        case CAHUTE_PICTURE_PIXEL_RGB565:
            dw.type = DW_RGB565;
            bpp = 2;
        }

        dw.detail.byte.dest = dest_uncasted;
        dw.detail.byte.eoil = 0;
        dw.detail.byte.eool = 0;

        switch (dest_flags) {
        case 0:
            dw.detail.byte.eoil = 1;
            break;

        case DWFLAG_FLIP_OUTER:
            dest_ini_offset = (src_outer_size - 1) * src_inner_size;
            dw.detail.byte.eoil = 1;
            dw.detail.byte.eool = -2 * src_inner_size;
            break;

        case DWFLAG_FLIP_INNER:
            dest_ini_offset = src_inner_size - 1;
            dw.detail.byte.eoil = -1;
            dw.detail.byte.eool = 2 * src_inner_size;
            break;

        case DWFLAG_FLIP_OUTER | DWFLAG_FLIP_INNER:
            dest_ini_offset = src_outer_size * src_inner_size - 1;
            dw.detail.byte.eoil = -1;
            break;

        case DWFLAG_FLIP_AXIS:
            dw.detail.byte.eoil = src_outer_size;
            dw.detail.byte.eool = -src_inner_size * src_outer_size + 1;
            break;

        case DWFLAG_FLIP_AXIS | DWFLAG_FLIP_OUTER:
            dest_ini_offset = src_outer_size - 1;
            dw.detail.byte.eoil = src_outer_size;
            dw.detail.byte.eool = -src_inner_size * src_outer_size - 1;
            break;

        case DWFLAG_FLIP_AXIS | DWFLAG_FLIP_INNER:
            dest_ini_offset = (src_inner_size - 1) * src_outer_size;
            dw.detail.byte.eoil = -src_outer_size;
            dw.detail.byte.eool = src_inner_size * src_outer_size + 1;
            break;

        case DWFLAG_FLIP_AXIS | DWFLAG_FLIP_OUTER | DWFLAG_FLIP_INNER:
            dest_ini_offset = src_inner_size * src_outer_size - 1;
            dw.detail.byte.eoil = -src_outer_size;
            dw.detail.byte.eool = src_inner_size * src_outer_size - 1;
        }

        dw.detail.byte.dest += dest_ini_offset * bpp;
        dw.detail.byte.eoil *= bpp;
        dw.detail.byte.eool *= bpp;
    } break;

    default:
        CAHUTE_RETURN_IMPL(
            context,
            "Destination format writing not implemented yet."
        );
    }

    /* Initialize source format reading. */
    switch (src_format & ~255) {
    case CAHUTE_PICTURE_PIXEL_MONO1P:
        si.type = SI_MONO1P;
        si.detail.mono1.src = src_uncasted;
        si.detail.mono1.mask = 128;
        si.detail.mono1.xor_mask = 0;
        break;

    case CAHUTE_PICTURE_PIXEL_MONO1C:
        si.type = SI_MONO1C;
        si.detail.mono1.src = src_uncasted;
        si.detail.mono1.mask = 128;
        si.detail.mono1.xor_mask = 0;
        break;

    case CAHUTE_PICTURE_PIXEL_MONOIP:
        si.type = SI_MONO1P;
        si.detail.mono1.src = src_uncasted;
        si.detail.mono1.mask = 128;
        si.detail.mono1.xor_mask = 255;
        break;

    case CAHUTE_PICTURE_PIXEL_MONOIC:
        si.type = SI_MONO1C;
        si.detail.mono1.src = src_uncasted;
        si.detail.mono1.mask = 128;
        si.detail.mono1.xor_mask = 255;
        break;

    case CAHUTE_PICTURE_PIXEL_MONO1PR:
        si.type = SI_MONO1PR;
        si.detail.mono1.src = src_uncasted;
        si.detail.mono1.mask = 1;
        si.detail.mono1.xor_mask = 0;
        break;

    case CAHUTE_PICTURE_PIXEL_MONO1CR:
        si.type = SI_MONO1CR;
        si.detail.mono1.src = src_uncasted;
        si.detail.mono1.mask = 1;
        si.detail.mono1.xor_mask = 0;
        break;

    case CAHUTE_PICTURE_PIXEL_MONOIPR:
        si.type = SI_MONO1PR;
        si.detail.mono1.src = src_uncasted;
        si.detail.mono1.mask = 1;
        si.detail.mono1.xor_mask = 255;
        break;

    case CAHUTE_PICTURE_PIXEL_MONOICR:
        si.type = SI_MONO1CR;
        si.detail.mono1.src = src_uncasted;
        si.detail.mono1.mask = 1;
        si.detail.mono1.xor_mask = 255;
        break;

    case CAHUTE_PICTURE_PIXEL_MONO1P8:
        si.type = SI_MONO1P8;
        si.detail.mono1x8.src = src_uncasted;
        si.detail.mono1x8.mask = 128;
        si.detail.mono1x8.xor_mask = 0;
        break;

    case CAHUTE_PICTURE_PIXEL_MONOIP8:
        si.type = SI_MONO1P8;
        si.detail.mono1x8.src = src_uncasted;
        si.detail.mono1x8.mask = 128;
        si.detail.mono1x8.xor_mask = 255;
        break;

    case CAHUTE_PICTURE_PIXEL_MONO1P8R:
        si.type = SI_MONO1P8R;
        si.detail.mono1x8.src = src_uncasted;
        si.detail.mono1x8.mask = 1;
        si.detail.mono1x8.xor_mask = 0;
        break;

    case CAHUTE_PICTURE_PIXEL_MONOIP8R:
        si.type = SI_MONO1P8R;
        si.detail.mono1x8.src = src_uncasted;
        si.detail.mono1x8.mask = 1;
        si.detail.mono1x8.xor_mask = 255;
        break;

    case CAHUTE_PICTURE_PIXEL_GRAYDP:
    case CAHUTE_PICTURE_PIXEL_GRAYDC: {
        size_t frame_size;

        switch (src_format & ~7) {
        case CAHUTE_PICTURE_PIXEL_GRAYDP:
            si.type = SI_GRAYDP;
            frame_size = src_outer_size
                         * ((src_inner_size >> 3) + !!(src_inner_size & 7));
            break;

        default:
            si.type = SI_GRAYDC;
            frame_size = src_outer_size * src_inner_size;
            frame_size = (frame_size >> 3) + !!(frame_size & 7);
        }

        si.detail.grayd.src1 = src_uncasted;
        si.detail.grayd.src2 = si.detail.grayd.src1 + frame_size;
        si.detail.grayd.mask = 128;
    } break;

    case CAHUTE_PICTURE_PIXEL_CUSTOMTP:
    case CAHUTE_PICTURE_PIXEL_CUSTOMTC:
    case CAHUTE_PICTURE_PIXEL_CUSTOMTPR:
    case CAHUTE_PICTURE_PIXEL_CUSTOMTCR:
    case CAHUTE_PICTURE_PIXEL_CUSTOMTP8:
    case CAHUTE_PICTURE_PIXEL_CUSTOMTP8R: {
        cahute_u8 const *src = src_uncasted;
        size_t frame_size;

        switch (src_format & ~255) {
        case CAHUTE_PICTURE_PIXEL_CUSTOMTP:
        case CAHUTE_PICTURE_PIXEL_CUSTOMTPR:
            frame_size = src_outer_size
                         * ((src_inner_size >> 3) + !!(src_inner_size & 7));
            break;

        case CAHUTE_PICTURE_PIXEL_CUSTOMTP8:
        case CAHUTE_PICTURE_PIXEL_CUSTOMTP8R:
            frame_size = src_inner_size
                         * ((src_outer_size >> 3) + !!(src_outer_size & 7));
            break;

        default:
            frame_size = src_outer_size * src_inner_size;
            frame_size = (frame_size >> 3) + !!(frame_size & 7);
        }

        switch (src_format & ~255) {
        case CAHUTE_PICTURE_PIXEL_CUSTOMTP:
            si.type = SI_CUSTOMTP;
            si.detail.customt.mask = 128;
            break;

        case CAHUTE_PICTURE_PIXEL_CUSTOMTC:
            si.type = SI_CUSTOMTC;
            si.detail.customt.mask = 128;
            break;

        case CAHUTE_PICTURE_PIXEL_CUSTOMTPR:
            si.type = SI_CUSTOMTPR;
            si.detail.customt.mask = 1;
            break;

        case CAHUTE_PICTURE_PIXEL_CUSTOMTCR:
            si.type = SI_CUSTOMTCR;
            si.detail.customt.mask = 1;
            break;

        case CAHUTE_PICTURE_PIXEL_CUSTOMTP8:
            si.type = SI_CUSTOMTP8;
            si.detail.customt.mask = 128;
            break;

        case CAHUTE_PICTURE_PIXEL_CUSTOMTP8R:
            si.type = SI_CUSTOMTP8R;
            si.detail.customt.mask = 1;
        }

        si.detail.customt.code1 = src[0] & 15;
        si.detail.customt.src1 = &src[1];
        src += frame_size + 3;

        si.detail.customt.code2 = src[0] & 15;
        si.detail.customt.src2 = &src[1];
        src += frame_size + 3;

        si.detail.customt.code3 = src[0] & 15;
        si.detail.customt.src3 = &src[1];
    } break;

    case CAHUTE_PICTURE_PIXEL_RGBX1111P:
    case CAHUTE_PICTURE_PIXEL_RGBX1111C:
        if ((src_format & ~255) == CAHUTE_PICTURE_PIXEL_RGBX1111P)
            si.type = SI_RGBX1111P;
        else
            si.type = SI_RGBX1111C;

        si.detail.rgbx1111.src = src_uncasted;
        si.detail.rgbx1111.mask = 240;
        break;

    case CAHUTE_PICTURE_PIXEL_RGB565:
        si.type = SI_RGB565;
        si.detail.byte.src = src_uncasted;
        break;

    case CAHUTE_PICTURE_PIXEL_XRGB8888:
        si.type = SI_XRGB8888;
        si.detail.byte.src = src_uncasted;
        break;

    default:
        CAHUTE_RETURN_IMPL(
            context,
            "Source format reading not implemented yet."
        );
    }

    src_outer_left = src_outer_size;
    src_inner_left = src_inner_size;

    /* The loop here is akin to text conversion, as it has the following steps:
     * - Read the current pixel as RGB in the source picture in source order.
     * - Move to the next pixel on the source picture, in source order.
     * - Write the pixel on the destination picture, in source order (not
     *   destination order!). */
    while (src_outer_left) {
        int r, g, b, a = 255;

        src_inner_left--;

        /* Source pixel iterator specific code.
         * NOTE: The iterator can detect whether the iterator is at the end
         *       of an inner group (e.g. row) by checking
         *       whether `!src_inner_left`. */
        switch (si.type) {
        case SI_MONO1P:
            r = (*si.detail.mono1.src ^ si.detail.mono1.xor_mask)
                        & si.detail.mono1.mask
                    ? 0
                    : 255;
            g = r;
            b = r;

            if (src_inner_left) {
                si.detail.mono1.src += si.detail.mono1.mask & 1;
                si.detail.mono1.mask = (si.detail.mono1.mask >> 1)
                                       | ((si.detail.mono1.mask & 1) << 7);
            } else {
                si.detail.mono1.src++;
                si.detail.mono1.mask = 128;
            }
            break;

        case SI_MONO1PR:
            r = (*si.detail.mono1.src ^ si.detail.mono1.xor_mask)
                        & si.detail.mono1.mask
                    ? 0
                    : 255;
            g = r;
            b = r;

            if (src_inner_left) {
                si.detail.mono1.src += (si.detail.mono1.mask & 128) >> 7;
                si.detail.mono1.mask = ((si.detail.mono1.mask << 1) & 255)
                                       | ((si.detail.mono1.mask & 128) >> 7);
            } else {
                si.detail.mono1.src++;
                si.detail.mono1.mask = 1;
            }
            break;

        case SI_MONO1C:
            r = (*si.detail.mono1.src ^ si.detail.mono1.xor_mask)
                        & si.detail.mono1.mask
                    ? 0
                    : 255;
            g = r;
            b = r;

            /* Never force go to the next byte. */
            si.detail.mono1.src += si.detail.mono1.mask & 1;
            si.detail.mono1.mask = (si.detail.mono1.mask >> 1)
                                   | ((si.detail.mono1.mask & 1) << 7);
            break;

        case SI_MONO1CR:
            r = (*si.detail.mono1.src ^ si.detail.mono1.xor_mask)
                        & si.detail.mono1.mask
                    ? 0
                    : 255;
            g = r;
            b = r;

            /* Never force go to the next byte. */
            si.detail.mono1.src += (si.detail.mono1.mask & 128) >> 7;
            si.detail.mono1.mask = ((si.detail.mono1.mask << 1) & 255)
                                   | ((si.detail.mono1.mask & 128) >> 7);
            break;

        case SI_MONO1P8:
            r = (*si.detail.mono1x8.src++ ^ si.detail.mono1x8.xor_mask)
                        & si.detail.mono1x8.mask
                    ? 0
                    : 255;
            g = r;
            b = r;

            if (src_inner_left) {
            } else if (si.detail.mono1x8.mask & 1)
                si.detail.mono1x8.mask = 128;
            else {
                si.detail.mono1x8.src -= src_inner_size;
                si.detail.mono1x8.mask >>= 1;
            }
            break;

        case SI_MONO1P8R:
            r = (*si.detail.mono1x8.src++ ^ si.detail.mono1x8.xor_mask)
                        & si.detail.mono1x8.mask
                    ? 0
                    : 255;
            g = r;
            b = r;

            if (src_inner_left) {
            } else if (si.detail.mono1x8.mask & 128)
                si.detail.mono1x8.mask = 1;
            else {
                si.detail.mono1x8.src -= src_inner_size;
                si.detail.mono1x8.mask <<= 1;
            }
            break;

        case SI_GRAYDP: {
            int index =
                (*si.detail.grayd.src1 & si.detail.grayd.mask ? 2 : 0)
                | (*si.detail.grayd.src2 & si.detail.grayd.mask ? 1 : 0);
            int src_offset;

            r = colors_1p_dual_b[index];
            g = r;
            b = r;

            if (src_inner_left) {
                src_offset = si.detail.grayd.mask & 1;
                si.detail.grayd.mask = (si.detail.grayd.mask >> 1)
                                       | ((si.detail.grayd.mask & 1) << 7);
            } else {
                src_offset = 1;
                si.detail.grayd.mask = 128;
            }

            si.detail.grayd.src1 += src_offset;
            si.detail.grayd.src2 += src_offset;
        }

        break;

        case SI_GRAYDC: {
            int index =
                (*si.detail.grayd.src1 & si.detail.grayd.mask ? 2 : 0)
                | (*si.detail.grayd.src2 & si.detail.grayd.mask ? 1 : 0);
            int src_offset;

            r = colors_1p_dual_b[index];
            g = r;
            b = r;

            src_offset = si.detail.grayd.mask & 1;
            si.detail.grayd.mask = (si.detail.grayd.mask >> 1)
                                   | ((si.detail.grayd.mask & 1) << 7);

            si.detail.grayd.src1 += src_offset;
            si.detail.grayd.src2 += src_offset;
        } break;

        case SI_CUSTOMTP: {
            int index = 0, mask, src_offset;

            mask = si.detail.customt.mask;
            if (*si.detail.customt.src1 & mask)
                index |= si.detail.customt.code1;
            if (*si.detail.customt.src2 & mask)
                index |= si.detail.customt.code2;
            if (*si.detail.customt.src3 & mask)
                index |= si.detail.customt.code3;

            r = colors_customt_r[index];
            g = colors_customt_g[index];
            b = colors_customt_b[index];

            if (src_inner_left) {
                src_offset = mask & 1;
                si.detail.customt.mask = (mask >> 1) | ((mask & 1) << 7);
            } else {
                src_offset = 1;
                si.detail.customt.mask = 128;
            }

            si.detail.customt.src1 += src_offset;
            si.detail.customt.src2 += src_offset;
            si.detail.customt.src3 += src_offset;
        } break;

        case SI_CUSTOMTPR: {
            int index = 0, mask, src_offset;

            mask = si.detail.customt.mask;
            if (*si.detail.customt.src1 & mask)
                index |= si.detail.customt.code1;
            if (*si.detail.customt.src2 & mask)
                index |= si.detail.customt.code2;
            if (*si.detail.customt.src3 & mask)
                index |= si.detail.customt.code3;

            r = colors_customt_r[index];
            g = colors_customt_g[index];
            b = colors_customt_b[index];

            if (src_inner_left) {
                src_offset = (mask & 128) >> 7;
                si.detail.customt.mask =
                    ((mask << 1) & 255) | ((mask & 128) >> 7);
            } else {
                src_offset = 1;
                si.detail.customt.mask = 1;
            }

            si.detail.customt.src1 += src_offset;
            si.detail.customt.src2 += src_offset;
            si.detail.customt.src3 += src_offset;
        } break;

        case SI_CUSTOMTC: {
            int index = 0, mask, src_offset;

            mask = si.detail.customt.mask;
            if (*si.detail.customt.src1 & mask)
                index |= si.detail.customt.code1;
            if (*si.detail.customt.src2 & mask)
                index |= si.detail.customt.code2;
            if (*si.detail.customt.src3 & mask)
                index |= si.detail.customt.code3;

            r = colors_customt_r[index];
            g = colors_customt_g[index];
            b = colors_customt_b[index];

            src_offset = mask & 1;
            si.detail.customt.mask = (mask >> 1) | ((mask & 1) << 7);

            si.detail.customt.src1 += src_offset;
            si.detail.customt.src2 += src_offset;
            si.detail.customt.src3 += src_offset;
        } break;

        case SI_CUSTOMTCR: {
            int index = 0, mask, src_offset;

            mask = si.detail.customt.mask;
            if (*si.detail.customt.src1 & mask)
                index |= si.detail.customt.code1;
            if (*si.detail.customt.src2 & mask)
                index |= si.detail.customt.code2;
            if (*si.detail.customt.src3 & mask)
                index |= si.detail.customt.code3;

            r = colors_customt_r[index];
            g = colors_customt_g[index];
            b = colors_customt_b[index];

            src_offset = (mask & 128) >> 7;
            si.detail.customt.mask = ((mask << 1) & 255) | ((mask & 128) >> 7);

            si.detail.customt.src1 += src_offset;
            si.detail.customt.src2 += src_offset;
            si.detail.customt.src3 += src_offset;
        } break;

        case SI_CUSTOMTP8: {
            int index = 0, mask;

            mask = si.detail.customt.mask;
            if (*si.detail.customt.src1++ & mask)
                index |= si.detail.customt.code1;
            if (*si.detail.customt.src2++ & mask)
                index |= si.detail.customt.code2;
            if (*si.detail.customt.src3++ & mask)
                index |= si.detail.customt.code3;

            r = colors_customt_r[index];
            g = colors_customt_g[index];
            b = colors_customt_b[index];

            if (src_inner_left) {
            } else if (mask & 1)
                si.detail.customt.mask = 128;
            else {
                si.detail.customt.src1 -= src_inner_size;
                si.detail.customt.src2 -= src_inner_size;
                si.detail.customt.src3 -= src_inner_size;
                si.detail.customt.mask = mask >> 1;
            }
        } break;

        case SI_CUSTOMTP8R: {
            int index = 0, mask;

            mask = si.detail.customt.mask;
            if (*si.detail.customt.src1++ & mask)
                index |= si.detail.customt.code1;
            if (*si.detail.customt.src2++ & mask)
                index |= si.detail.customt.code2;
            if (*si.detail.customt.src3++ & mask)
                index |= si.detail.customt.code3;

            r = colors_customt_r[index];
            g = colors_customt_g[index];
            b = colors_customt_b[index];

            if (src_inner_left) {
            } else if (mask & 128)
                si.detail.customt.mask = 1;
            else {
                si.detail.customt.src1 -= src_inner_size;
                si.detail.customt.src2 -= src_inner_size;
                si.detail.customt.src3 -= src_inner_size;
                si.detail.customt.mask = mask << 1;
            }
        } break;

        case SI_RGBX1111P: {
            int value = *si.detail.rgbx1111.src & si.detail.rgbx1111.mask;

            r = value & 136 ? 255 : 0;
            g = value & 68 ? 255 : 0;
            b = value & 34 ? 255 : 0;

            if (src_inner_left) {
                si.detail.rgbx1111.src += si.detail.rgbx1111.mask & 1;
                si.detail.rgbx1111.mask ^= 255;
            } else {
                si.detail.rgbx1111.src++;
                si.detail.rgbx1111.mask = 240;
            }
        } break;

        case SI_RGBX1111C: {
            int value = *si.detail.rgbx1111.src & si.detail.rgbx1111.mask;

            r = value & 136 ? 255 : 0;
            g = value & 68 ? 255 : 0;
            b = value & 34 ? 255 : 0;

            si.detail.rgbx1111.src += si.detail.rgbx1111.mask & 1;
            si.detail.rgbx1111.mask ^= 255;
        } break;

        case SI_RGB565:
            r = *si.detail.byte.src & 248;
            g = (*si.detail.byte.src++ & 7) << 5;
            g |= ((*si.detail.byte.src & 224) >> 3);
            b = (*si.detail.byte.src++ & 31) << 3;
            break;

        case SI_XRGB8888:
            si.detail.byte.src++;
            r = *si.detail.byte.src++;
            g = *si.detail.byte.src++;
            b = *si.detail.byte.src++;
            break;

        default:
            CAHUTE_RETURN_IMPL(
                context,
                "Missing support for pixel source iterator."
            );
        }

        if (!src_inner_left) {
            src_inner_left = src_inner_size;
            src_outer_left--;
        }

        /* Set the destination pixel. */
        dest_inner_left--;

        switch (dw.type) {
        case DW_RGB565:
            dw.detail.byte.dest[0] = (r & 248) | ((g & 224) >> 5);
            dw.detail.byte.dest[1] = ((g & 28) << 3) | ((b & 248) >> 3);

            dw.detail.byte.dest += dw.detail.byte.eoil;
            if (!dest_inner_left)
                dw.detail.byte.dest += dw.detail.byte.eool;
            break;

        case DW_XRGB8888:
            dw.detail.byte.dest[0] = a;
            dw.detail.byte.dest[1] = r;
            dw.detail.byte.dest[2] = g;
            dw.detail.byte.dest[3] = b;

            dw.detail.byte.dest += dw.detail.byte.eoil;
            if (!dest_inner_left)
                dw.detail.byte.dest += dw.detail.byte.eool;
            break;

        default:
            CAHUTE_RETURN_IMPL(
                context,
                "Missing support for pixel destination writer."
            );
        }

        if (!dest_inner_left)
            dest_inner_left = dest_inner_size;
    }

    return CAHUTE_OK;
}
