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
 * Receive a frame through screen capture.
 *
 * @param link Link for which to receive screens.
 * @param frame Function to call back.
 * @param timeout Timeout to apply.
 * @return Cahute error.
 */
CAHUTE_INTERNAL(int)
cahute_cas40_receive_screen(
    cahute_link *link,
    cahute_frame *frame,
    cahute_u8 const *header,
    unsigned long timeout
) {
    struct cahute_casiolink_data_description desc;
    cahute_u8 *buf = link->data_buffer;
    int err;

    do {
        err = cahute_cas40_receive_raw_data(link, header, timeout, &desc);
        if (err)
            return err;

        if (!memcmp(&buf[1], "DD", 2) || !memcmp(&buf[1], "DC", 2)) {
            int fmt = 0, height, width, rev;
            size_t expected_size;

            /* We actually unset the fact that the link is terminated here,
             * since every DD or DC packet is actually its own exchange. */
            link->flags &= ~CAHUTE_LINK_FLAG_TERMINATED;

            height = buf[3];
            width = buf[4];

            if (buf[5] == 0x00 && buf[6] == 'R')
                fmt |= CAHUTE_PICTURE_DIRECTION_TL;
            else if (buf[5] == 0x00 && buf[6] == 'D')
                fmt |= CAHUTE_PICTURE_DIRECTION_LT;
            else if (buf[5] == 0x01 && buf[6] == 'R')
                fmt |= CAHUTE_PICTURE_DIRECTION_BL;
            else if (buf[5] == 0x01 && buf[6] == 'U')
                fmt |= CAHUTE_PICTURE_DIRECTION_LB;
            else if (buf[5] == 0x10 && buf[6] == 'L')
                fmt |= CAHUTE_PICTURE_DIRECTION_TR;
            else if (buf[5] == 0x10 && buf[6] == 'D')
                fmt |= CAHUTE_PICTURE_DIRECTION_RT;
            else if (buf[5] == 0x11 && buf[6] == 'L')
                fmt |= CAHUTE_PICTURE_DIRECTION_BR;
            else if (buf[5] == 0x11 && buf[6] == 'U')
                fmt |= CAHUTE_PICTURE_DIRECTION_RB;
            else {
                msg(link->context,
                    ll_error,
                    "Unknown picture direction with start pos 0x%02X and "
                    "direction %c.",
                    buf[5],
                    buf[6]);
                continue;
            }

            if (buf[7] != 'W') {
                msg(link->context, ll_error, "Unknown byte direction.");
                mem(link->context, ll_error, &buf[7], 1);
                continue;
            }

            if (buf[8] == 'R')
                rev = 1;
            else if (buf[8] == 'F')
                rev = 0;
            else {
                msg(link->context, ll_error, "Unknown bit weight %c.", buf[8]);
                continue;
            }

            if (buf[5] & 0x10)
                rev = !rev;

            if (buf[2] != 'C') {
                switch (fmt) {
                case CAHUTE_PICTURE_DIRECTION_TL:
                case CAHUTE_PICTURE_DIRECTION_TR:
                case CAHUTE_PICTURE_DIRECTION_BL:
                case CAHUTE_PICTURE_DIRECTION_BR:
                    fmt |= rev ? CAHUTE_PICTURE_PIXEL_MONO1PR
                               : CAHUTE_PICTURE_PIXEL_MONO1P;
                    break;

                default:
                    fmt |= rev ? CAHUTE_PICTURE_PIXEL_MONO1P8R
                               : CAHUTE_PICTURE_PIXEL_MONO1P8;
                }
            } else {
                switch (fmt) {
                case CAHUTE_PICTURE_DIRECTION_TL:
                case CAHUTE_PICTURE_DIRECTION_TR:
                case CAHUTE_PICTURE_DIRECTION_BL:
                case CAHUTE_PICTURE_DIRECTION_BR:
                    fmt |= rev ? CAHUTE_PICTURE_PIXEL_CUSTOMTPR
                               : CAHUTE_PICTURE_PIXEL_CUSTOMTP;
                    break;

                default:
                    fmt |= rev ? CAHUTE_PICTURE_PIXEL_CUSTOMTP8R
                               : CAHUTE_PICTURE_PIXEL_CUSTOMTP8;
                }
            }

            err = cahute_get_picture_size(
                link->context,
                &expected_size,
                fmt,
                width,
                height
            );
            if (err)
                return err;

            if (link->data_buffer_size != 42 + expected_size) {
                msg(link->context,
                    ll_error,
                    "Invalid data size %" CAHUTE_PRIuSIZE
                    " (expected: %" CAHUTE_PRIuSIZE ")",
                    link->data_buffer_size,
                    42 + expected_size);
                continue;
            }

            frame->cahute_frame_width = width;
            frame->cahute_frame_height = height;
            frame->cahute_frame_format = fmt;
            frame->cahute_frame_data = &buf[41];
        } else
            continue;

        /* Frame is ready! */
        break;
    } while (1);

    return CAHUTE_OK;
}
