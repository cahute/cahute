.. _header-ref-cahute-picture:

``<cahute/picture.h>`` -- Picture format related utilities for Cahute
=====================================================================

Macro definitions
-----------------

.. _header-ref-cahute-picture-direction:

Picture directions
~~~~~~~~~~~~~~~~~~

``CAHUTE_PICTURE_DIRECTION_*`` are constants representing the direction in
the picture of the pixels in the data, over 3 bits; see
:ref:`format-topic-picture-direction` for more information.

.. c:macro:: CAHUTE_PICTURE_DIRECTION_TL

    Constant representing vertical-first, top-to-bottom, left-to-right.

.. c:macro:: CAHUTE_PICTURE_DIRECTION_TR

    Constant representing vertical-first, top-to-bottom, right-to-left.

.. c:macro:: CAHUTE_PICTURE_DIRECTION_BL

    Constant representing vertical-first, bottom-to-top, left-to-right.

.. c:macro:: CAHUTE_PICTURE_DIRECTION_BR

    Constant representing vertical-first, bottom-to-top, right-to-left.

.. c:macro:: CAHUTE_PICTURE_DIRECTION_LT

    Constant representing horizontal-first, left-to-right, top-to-bottom.

.. c:macro:: CAHUTE_PICTURE_DIRECTION_LB

    Constant representing horizontal-first, left-to-right, bottom-to-top.

.. c:macro:: CAHUTE_PICTURE_DIRECTION_RT

    Constant representing horizontal-first, right-to-left, top-to-bottom.

.. c:macro:: CAHUTE_PICTURE_DIRECTION_RB

    Constant representing horizontal-first, right-to-left, bottom-to-top.

.. _header-ref-cahute-picture-pixel:

Picture pixel formats
~~~~~~~~~~~~~~~~~~~~~

``CAHUTE_PICTURE_PIXEL_*`` are constants representing pixel formats;
see :ref:`format-topic-picture-pixel` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_MONO1P

    Constant representing the 1bpp padded format.

    See :ref:`format-topic-picture-pixel-mono1` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_MONO1C

    Constant representing the 1bpp compact format.

    See :ref:`format-topic-picture-pixel-mono1` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_MONOIP

    Constant representing the 1bpp inverted padded format.

    See :ref:`format-topic-picture-pixel-mono1` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_MONOIC

    Constant representing the 1bpp inverted compact format.

    See :ref:`format-topic-picture-pixel-mono1` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_MONO1PR

    Constant representing the 1bpp padded format, with reverse mask
    direction.

    See :ref:`format-topic-picture-pixel-mono1` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_MONO1CR

    Constant representing the 1bpp padded format, with reverse mask
    direction.

    See :ref:`format-topic-picture-pixel-mono1` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_MONOIPR

    Constant representing the 1bpp inverted padded format, with reverse mask
    direction.

    See :ref:`format-topic-picture-pixel-mono1` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_MONOICR

    Constant representing the 1bpp inverted compact format, with reverse mask
    direction.

    See :ref:`format-topic-picture-pixel-mono1` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_MONO1P8

    Constant representing the 1bpp padded format, with alignment applying to
    8-bit bytes instead of bits.

    See :ref:`format-topic-picture-pixel-mono1x8` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_MONOIP8

    Constant representing the 1bpp padded format, with alignment applying to
    8-bit bytes instead of bits and inverted colors.

    See :ref:`format-topic-picture-pixel-mono1x8` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_MONO1P8R

    Constant representing the 1bpp padded format, with alignment applying to
    8-bit bytes instead of bits and reverse mask direction.

    See :ref:`format-topic-picture-pixel-mono1x8` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_MONOIP8R

    Constant representing the 1bpp padded format, with alignment applying to
    8-bit bytes instead of bits, reverse mask direction and inverted colors.

    See :ref:`format-topic-picture-pixel-mono1x8` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_GRAYDP

    Constant representing the dual 1bpp padded format.

    See :ref:`format-topic-picture-pixel-grayd` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_GRAYDC

    Constant representing the dual 1bpp compact format.

    See :ref:`format-topic-picture-pixel-grayd` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_CUSTOMTP

    Constant representing the custom triple 1bpp padded format, with prefix
    and CAS40 spacing.

    See :ref:`format-topic-picture-pixel-customt` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_CUSTOMTC

    Constant representing the custom triple 1bpp compact format, with prefix
    and CAS40 spacing.

    See :ref:`format-topic-picture-pixel-customt` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_CUSTOMTPR

    Constant representing the custom triple 1bpp padded format, with prefix,
    CAS40 spacing and reverse mask direction.

    See :ref:`format-topic-picture-pixel-customt` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_CUSTOMTCR

    Constant representing the custom triple 1bpp compact format, with prefix,
    CAS40 spacing and reverse mask direction.

    See :ref:`format-topic-picture-pixel-customt` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_CUSTOMTP8

    Constant representing the custom triple 1bpp padded format, with prefix,
    CAS40 spacing and alignment applying to 8-bit bytes instead of bits.

    See :ref:`format-topic-picture-pixel-customtx8` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_CUSTOMTP8R

    Constant representing the custom triple 1bpp padded format, with prefix,
    CAS40 spacing, alignment applying to 8-bit bytes instead of bits and
    reverse mask direction.

    See :ref:`format-topic-picture-pixel-customtx8` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_RGBX1111P

    Constant representing the 4bpp padded format.

    See :ref:`format-topic-picture-pixel-rgbx1111` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_RGBX1111C

    Constant representing the 4bpp compact format.

    See :ref:`format-topic-picture-pixel-rgbx1111` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_RGB565

    Constant representing the RGB565 format.

    See :ref:`format-topic-picture-pixel-rgb565` for more information.

.. c:macro:: CAHUTE_PICTURE_PIXEL_XRGB8888

    Constant representing the XRGB8888 format.

    See :ref:`format-topic-picture-pixel-xrgb8888` for more information.

.. _header-ref-cahute-picture-format:

Picture formats
~~~~~~~~~~~~~~~

A full picture format is composed of the following, OR'd:

* A pixel format, as one of the ``CAHUTE_PICTURE_PIXEL_*`` constants;
  see :ref:`header-ref-cahute-picture-direction`.
* A direction, as one of the ``CAHUTE_PICTURE_DIRECTION_*`` constants
  (by default, ``CAHUTE_PICTURE_DIRECTION_TL``).

For example, the following represents a 1bpp monochrome picture with
pixels provided bottom-to-top, right-to-left:

.. code-block:: c

    CAHUTE_PICTURE_PIXEL_MONO1P | CAHUTE_PICTURE_DIRECTION_BR

Type definitions
----------------

.. c:struct:: cahute_frame

    Screenstreaming frame details for screenstreaming.

    .. c:member:: int cahute_frame_width

        Width of the frame, in pixels.

    .. c:member:: int cahute_frame_height

        Height of the frame, in pixels.

    .. c:member:: int cahute_frame_format

        Format of the frame; see :ref:`header-ref-cahute-picture-format`
        for more information.

    .. c:member:: cahute_u8 const *cahute_frame_data

        Frame contents encoded with the format described above.

Function declarations
---------------------

.. c:function:: int cahute_convert_picture(cahute_context *context, \
    void *dest, int dest_format, void const *src, int src_format, \
    int width, int height)

    Convert picture data from a source to a destination format.

    This returns :c:macro:`CAHUTE_ERROR_IMPL` if the conversion from the
    source format to the destination format is not implemented.
    To avoid unnecessary preliminary operations in this case, this check can
    also be done pre-emptively by using :c:func:`cahute_can_convert_picture`.

    :param context: Context in which to run the function.
    :param dest: Destination picture data.
    :param dest_format: Format to write picture data in on the destination;
        see :ref:`header-ref-cahute-picture-format` for more information.
    :param src: Source picture data.
    :param src_format: Format of the source picture data; see
        :ref:`header-ref-cahute-picture-format` for more information.
    :param width: Picture width.
    :param height: Picture height.
    :return: Error, or 0 if the operation was successful.

.. c:function:: int cahute_can_convert_picture(cahute_context *context, \
    int dest_format, int src_format, int checkp)

    Check whether picture data can be converted from a source to a
    destination format using Cahute.

    :param context: Context in which to run the function.
    :param dest_format: Destination format; see
        :ref:`header-ref-cahute-picture-format` for more information.
    :param src_format: Source format; see
        :ref:`header-ref-cahute-picture-format` for more information.
    :param checkp: Pointer to the value to set with the result;
        either 1 if the conversion is available, or 0 otherwise.
    :return: Error, or 0 if the operation was successful.

.. c:function:: int cahute_convert_picture_from_frame( \
    cahute_context *context, void *dest, \
    int dest_format, cahute_frame const *frame)

    Convert picture data from a frame to a destination format.

    :param context: Context in which to run the function.
    :param dest: Destination picture data.
    :param dest_format: Format to write picture data in on the destination;
        see :ref:`header-ref-cahute-picture-format` for more information.
    :param frame: Frame to get source picture data and metadata from.
    :return: Error, or 0 if the operation was successful.

.. c:function:: int cahute_blit_picture( \
    cahute_context *context, void *dest, int dest_format, int dest_width, \
    int dest_height, void const *src, int src_format, int src_width, \
    int src_height, int y, int x)

    Blit a source picture onto a destination picture.

    :param context: Context in which to run the function.
    :param dest: Destination picture data.
    :param dest_format: Format of the destination picture;
        see :ref:`header-ref-cahute-picture-format` for more information.
    :param dest_width: Width of the destination picture.
    :param dest_height: Height of the destination picture.
    :param src: Source picture data.
    :param src_format: Format of the source picture; see
        :ref:`header-ref-cahute-picture-format` for more information.
    :param src_width: Width of the source picture.
    :param src_height: Height of the source picture.
    :param y: Y coordinate on the destination picture at which to blit the
        source picture.
    :param x: X coordinate on the destination picture at which to blit the
        source picture.
    :return: Error, or 0 if the operation was successful.
