Picture formats
===============

This document describes the various picture formats used by CASIO or other
software surrounding its calculators in protocols and file formats.

.. _format-topic-picture-direction:

Picture directions
------------------

Cahute supports all pixel directions, among all combinations:

.. list-table::

    * - Outer axis
      - Vertical direction
      - Horizontal direction
      - Constant
    * - Vertical
      - Top-to-bottom
      - Left-to-right
      - :c:macro:`CAHUTE_PICTURE_DIRECTION_TL`
    * - Vertical
      - Top-to-bottom
      - Right-to-left
      - :c:macro:`CAHUTE_PICTURE_DIRECTION_TR`
    * - Vertical
      - Bottom-to-top
      - Left-to-right
      - :c:macro:`CAHUTE_PICTURE_DIRECTION_BL`
    * - Vertical
      - Bottom-to-top
      - Right-to-left
      - :c:macro:`CAHUTE_PICTURE_DIRECTION_BR`
    * - Horizontal
      - Top-to-bottom
      - Left-to-right
      - :c:macro:`CAHUTE_PICTURE_DIRECTION_LT`
    * - Horizontal
      - Top-to-bottom
      - Right-to-left
      - :c:macro:`CAHUTE_PICTURE_DIRECTION_RT`
    * - Horizontal
      - Bottom-to-top
      - Left-to-right
      - :c:macro:`CAHUTE_PICTURE_DIRECTION_LB`
    * - Horizontal
      - Bottom-to-top
      - Right-to-left
      - :c:macro:`CAHUTE_PICTURE_DIRECTION_RB`

.. _format-topic-picture-pixel:

Pixel formats
-------------

All picture formats with Cahute are bitmap, i.e. a 2D matrix of pixels.
Pixel formats are independent of the direction defined above, and only suppose
an outer dimension and an inner dimension.

Taking the most common direction (top-to-bottom, left-to-right), the outer
dimension would be vertical, and the inner dimension would be horizontal.

.. _format-topic-picture-pixel-mono1:

Monochrome 1bpp picture formats
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

These formats use 1 bit per pixel, meaning a byte (8 bits) contains up to
8 pixels.

There are multiple elements that can vary independently for this format:

* The mask direction, i.e. whether 8-bit bytes should be explored from MSb
  (most significant bit) to LSb (least significant bit), or "in reverse",
  from LSb to MSb.
* The colors, i.e. what 0 or 1 represents.
  By default, 1 represents black whereas 0 represents white, but a variation
  known as "inverted" can make that 0 represents black and 1 represents white.
* With or without padding; the second option being known as "compact".

  Padding means that after every group of pixels for one coordinate of the
  outer dimension, there might be additional bytes, so that the group of
  pixels for the next coordinate of the outer dimension starts on a new byte.

  For example, in a top-to-bottom, left-to-right picture of 10x8 pixels:

  - With padding, every row is 2 bytes where the last 6 bits of the last byte
    are not used. The second row starts at the 17th bit, i.e. at the start of
    the 3rd byte.
  - Without padding, every row is 10 bits exactly. The second row starts at
    the 11th bit, i.e. in the 3rd bit of the 2nd byte.

The constants corresponding to this picture format are the following:

+----------------+----------+---------+-----------------------------------------+
| Mask Direction | Colors   | Padding | Constant                                |
+================+==========+=========+=========================================+
| MSb to LSb     | Default  | Padded  | :c:macro:`CAHUTE_PICTURE_PIXEL_MONO1P`  |
|                |          +---------+-----------------------------------------+
|                |          | Compact | :c:macro:`CAHUTE_PICTURE_PIXEL_MONO1C`  |
|                +----------+---------+-----------------------------------------+
|                | Inverted | Padded  | :c:macro:`CAHUTE_PICTURE_PIXEL_MONOIP`  |
|                |          +---------+-----------------------------------------+
|                |          | Compact | :c:macro:`CAHUTE_PICTURE_PIXEL_MONOIC`  |
+----------------+----------+---------+-----------------------------------------+
| LSb to MSb     | Default  | Padded  | :c:macro:`CAHUTE_PICTURE_PIXEL_MONO1PR` |
|                |          +---------+-----------------------------------------+
|                |          | Compact | :c:macro:`CAHUTE_PICTURE_PIXEL_MONO1CR` |
|                +----------+---------+-----------------------------------------+
|                | Inverted | Padded  | :c:macro:`CAHUTE_PICTURE_PIXEL_MONOIPR` |
|                |          +---------+-----------------------------------------+
|                |          | Compact | :c:macro:`CAHUTE_PICTURE_PIXEL_MONOICR` |
+----------------+----------+---------+-----------------------------------------+

.. _format-topic-picture-pixel-mono1x8:

Monochrome 1bpp picture formats with 8-bit outer groups
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

This format is equivalent to basic :ref:`monochrome 1bpp picture formats
<format-topic-picture-pixel-mono1>`, with the important exception that the
provided alignment works on bytes (i.e. groups of 8 bits or pixels) instead of
bits. This makes the padding mandatory.

This means:

* With the outer dimension being vertical, every byte represents a group of
  8 vertical pixels.
* With the outer dimension being horizontal, every byte represents a group of
  8 horizontal pixels.

For example, with an RB (right-to-left, bottom-to-top) alignment, the pixel
organization is the following:

.. figure:: picture-format-mono1p8-rb.svg

    Pixel order in a MONO1P8R picture with RB direction.
    Blue arrows go from MSb to LSb.

The constants corresponding to this picture format are the following:

+----------------+----------+------------------------------------------+
| Mask Direction | Colors   | Constant                                 |
+================+==========+==========================================+
| MSb to LSb     | Default  | :c:macro:`CAHUTE_PICTURE_PIXEL_MONO1P8`  |
|                +----------+------------------------------------------+
|                | Inverted | :c:macro:`CAHUTE_PICTURE_PIXEL_MONOIP8`  |
+----------------+----------+------------------------------------------+
| LSb to MSb     | Default  | :c:macro:`CAHUTE_PICTURE_PIXEL_MONO1P8R` |
|                +----------+------------------------------------------+
|                | Inverted | :c:macro:`CAHUTE_PICTURE_PIXEL_MONOIP8R` |
+----------------+----------+------------------------------------------+

.. _format-topic-picture-pixel-grayd:

Gray double 1bpp picture formats
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

This format represents two :ref:`1bpp pictures
<format-topic-picture-pixel-mono1>`, both with the same direction and sizes.

This leads to every pixel being represented by two bits, where the MSb is
the corresponding bit in the first picture and the LSb is the corresponding
bit in the second picture.

The structure of the format is the following, with *FS* being the size of
every frame:

.. list-table::
    :header-rows: 1

    * - Offset
      - Size
      - Field name
      - Description
    * - 0
      - *FS* B
      - Frame 1 Data
      - Data of the first frame.
    * - *FS*
      - *FS* B
      - Frame 2 Data
      - Data of the second frame.

The palette is the following:

.. list-table::

    * - Value
      - sRGB hex code
      - Color name
    * - 0 (``00``)
      - ``FFFFFF``
      - White
    * - 1 (``01``)
      - ``AAAAAA``
      - Light gray
    * - 2 (``10``)
      - ``777777``
      - Dark gray
    * - 3 (``11``)
      - ``000000``
      - Black

This format knows the same padding variation as the format it is based on,
with the corresponding constants being the following:

+----------------+---------+-----------------------------------------+
| Mask Direction | Padding | Constant                                |
+================+=========+=========================================+
| MSb to LSb     | Padded  | :c:macro:`CAHUTE_PICTURE_PIXEL_GRAYDP`  |
|                +---------+-----------------------------------------+
|                | Compact | :c:macro:`CAHUTE_PICTURE_PIXEL_GRAYDC`  |
+----------------+---------+-----------------------------------------+
| LSb to MSb     | Padded  | *N/A*                                   |
|                +---------+-----------------------------------------+
|                | Compact | *N/A*                                   |
+----------------+---------+-----------------------------------------+

.. _format-topic-picture-pixel-customt:

Custom triple 1bpp picture formats
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

This format represents three :ref:`1bpp sheets
<format-topic-picture-pixel-mono1>`,
each with a 1-byte prefix being the code of the sheet.

The structure of the format is the following, with *SDS* being the size of
every sheet's data and *SS* being the spacing size between every sheet:

.. list-table::
    :header-rows: 1

    * - Offset
      - Size
      - Field name
      - Description
    * - 0
      - 1 B
      - Sheet 1 Code
      - Color code of the first sheet.
    * - 1
      - *SDS* B
      - Sheet 1 Data
      - Data of the first sheet.
    * - 1 + *SDS*
      - *SS* B
      - Spacing
      -
    * - 1 + *SDS* + *SS*
      - 1 B
      - Sheet 2 Code
      - Color code of the second sheet.
    * - 2 + *SDS* + *SS*
      - *SDS* B
      - Sheet 2 Data
      - Data of the second sheet.
    * - 2 + 2 * *SDS* + *SS*
      - *SS* B
      - Spacing
      -
    * - 2 + 2 * *SDS* + 2 * *SS*
      - 1 B
      - Sheet 3 Code
      - Color code of the third sheet.
    * - 3 + 2 * *SDS* + 2 * *SS*
      - *SDS* B
      - Sheet 3 Data
      - Data of the third sheet.

This format is usually received as :ref:`CAS40 DC data
<protocol-topic-cas40-header-dc>`, and sheets are received as separate data
parts starting with the ``0x3A`` delimiter and ending with a 1-byte checksum,
meaning the spacing size between every sheet is 2 bytes.

For a given pixel, the codes corresponding to the sheets where the
corresponding bits are set are OR'd together to obtain the code of the color,
with the corresponding palette:

.. list-table::

    * - Index
      - sRGB hex code
      - Color name
    * - 0
      - FFFFFF
      - White
    * - 1
      - 0000FF
      - Blue
    * - 2
      - 008000
      - Green
    * - 3
      - 0080FF
      - Azure
    * - 4
      - FF0000
      - Red
    * - 5
      - FF00FF
      - Magenta
    * - 6
      - FF8000
      - Orange
    * - 7
      - FF80FF
      - Pink
    * - 8
      - 000000
      - Black
    * - 9
      - 0000FF
      - Blue
    * - 10
      - 008000
      - Green
    * - 11
      - 0080FF
      - Azure
    * - 12
      - FF0000
      - Red
    * - 13
      - FF00FF
      - Magenta
    * - 14
      - FF8000
      - Orange
    * - 15
      - 000000
      - Black

For example, say that the codes of our three sheets are 1, 2 and 12. If for
a given pixel, bits are set on sheet 1 and 3 but not on sheet 2, then the
obtained code for this pixel is ``12 | 1 = 13``, meaning magenta.

.. note::

    Since the palette only has 16 colors, only the bottom 4 bits of the
    sheet codes are used.

This format knows variations depending on the mask direction, padding within
every sheet's data, and spacing between sheets, with the corresponding
constants being the following:

+----------------+---------+---------------+-------------------------------------------+
| Mask Direction | Padding | Sheet spacing | Constant                                  |
+================+=========+===============+===========================================+
| MSb to LSb     | Padded  | CAS40         | :c:macro:`CAHUTE_PICTURE_PIXEL_CUSTOMTP`  |
|                +---------+---------------+-------------------------------------------+
|                | Compact | CAS40         | :c:macro:`CAHUTE_PICTURE_PIXEL_CUSTOMTC`  |
+----------------+---------+---------------+-------------------------------------------+
| LSb to MSb     | Padded  | CAS40         | :c:macro:`CAHUTE_PICTURE_PIXEL_CUSTOMTPR` |
|                +---------+---------------+-------------------------------------------+
|                | Compact | CAS40         | :c:macro:`CAHUTE_PICTURE_PIXEL_CUSTOMTCR` |
+----------------+---------+---------------+-------------------------------------------+

.. _format-topic-picture-pixel-customtx8:

Custom triple 1bpp picture formats with prefix and 8-bit outer groups
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

This format is equivalent to :ref:`format-topic-picture-pixel-customt`, except
it bears the alignment quirk described in
:ref:`format-topic-picture-pixel-mono1x8` within every sheet's data.

The corresponding constants are the following:

+----------------+---------------+--------------------------------------------+
| Mask Direction | Sheet spacing | Constant                                   |
+================+===============+============================================+
| MSb to LSb     | CAS40         | :c:macro:`CAHUTE_PICTURE_PIXEL_CUSTOMTP8`  |
+----------------+---------------+--------------------------------------------+
| LSb to MSb     | CAS40         | :c:macro:`CAHUTE_PICTURE_PIXEL_CUSTOMTP8R` |
+----------------+---------------+--------------------------------------------+

.. _format-topic-picture-pixel-rgbx1111:

RGBX1111 picture formats
~~~~~~~~~~~~~~~~~~~~~~~~

This format is one of the possible screen streaming formats for fx-CG
(Prizm) calculators, using the ``1RC3`` algorithm.

In this format, every pixel is represented by a nibble (group of
4 consecutive bits), where, from high to low order:

- If the first bit is on (``0b1``), then the red component is set.
- If the next bit is on (``0b1``), then the green component is set.
- If the next bit is on (``0b1``), then the blue component is set.
- The last bit is an alignment bit, and can be ignored.

As with :ref:`format-topic-picture-pixel-mono1`, since every pixel does not
occupy a whole byte, we can have padding or not at the end of every group
of pixels for a given outer coordinate. For example, with top-to-bottom,
left-to-right pictures of size 3x4:

* If the picture is padded, then every row is 2 bytes long, and the second
  byte will have its second nibble / last 4 bits unused. The second row starts
  at the 5th nibble, i.e. at the beginning of the 3rd byte.
* If the picture is compact, then every row is exactly 3 nibbles long.
  The second row starts at the 4th nibble, i.e. the second half of the
  2nd byte.

The corresponding constants are the following:

.. list-table::
    :header-rows: 1

    * - Padding
      - Constant
    * - Padded
      - :c:macro:`CAHUTE_PICTURE_PIXEL_RGBX1111P`
    * - Compact
      - :c:macro:`CAHUTE_PICTURE_PIXEL_RGBX1111C`

.. _format-topic-picture-pixel-rgb565:

R5G6B5 picture format
~~~~~~~~~~~~~~~~~~~~~

This format is the basic frame format for fx-CG (Prizm) calculators.
It is used for internal VRAM representations, as well as for screenstreaming
using the ``1RC2`` algorithm.

In this format, every pixel is represented by a 16-bit integer represented
using big endian, where, from high to low order:

- The first 5 bits represent the high 5 bits of the red component.
- The next 6 bits represent the high 6 bits of the green component.
- The last 5 bits represent the high 5 bits of the blue component.

The lower order bits are unset, meaning 65535 (``0xFFFF``) in RGB565 will
translate to ``F8FCF8`` in sRGB hex.

The corresponding constant is :c:macro:`CAHUTE_PICTURE_PIXEL_RGB565`.

.. _format-topic-picture-pixel-xrgb8888:

XRGB8888 picture format
~~~~~~~~~~~~~~~~~~~~~~~

This format uses 4 bytes per pixel, where the first byte is unused, the second
is the red value from 0 to 255, the third is the green value from 0 to 255,
and the fourth is the blue value from 0 to 255.

.. note::

    When writing such a format, the higher byte (interpreted as alpha value
    in other similar formats) is set to 255.

This is independent from the host endianness, meaning if you're using
32-bit integers to handle this format on little-endian machines, you should
consider it BGRX instead.

The corresponding constant is :c:macro:`CAHUTE_PICTURE_PIXEL_XRGB8888`.
