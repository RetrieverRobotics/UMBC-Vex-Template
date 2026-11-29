"""Generate the embedded V5 Brain UI logo from an image file."""

from __future__ import annotations

import argparse
from collections import deque
from pathlib import Path
from typing import Sequence

from PIL import Image


# UI logo dimensions
LOGO_WIDTH = 56
LOGO_HEIGHT = 56

# leave a small transparent margin around the resized artwork
CONTENT_WIDTH = 52
CONTENT_HEIGHT = 52

# generation defaults
DEFAULT_BACKGROUND = "#000000"
DEFAULT_BACKGROUND_TOLERANCE = 8
PIXELS_PER_LINE = 8

# image format constants
RGBA_CHANNEL_MAX = 255
RGB_CHANNELS = 3
RGBA_CHANNELS = 4
COLOR_HEX_LENGTH = 7
HEX_COLOR_PREFIX_LENGTH = 1
HEX_COLOR_CHANNEL_LENGTH = 2
EXPECTED_PIXEL_COUNT = LOGO_WIDTH * LOGO_HEIGHT

# output location relative to this tool's directory
SCRIPT_DIRECTORY = Path(__file__).resolve().parent
PROJECT_DIRECTORY = SCRIPT_DIRECTORY.parent.parent
DEFAULT_OUTPUT = PROJECT_DIRECTORY / "src" / "umbc" / "ui_logo.cpp"

RGBPixel = tuple[int, int, int]


def parse_color(value: str) -> RGBPixel:
    """Parse a command-line ``#RRGGBB`` color into an RGB tuple."""

    if len(value) != COLOR_HEX_LENGTH or not value.startswith("#"):
        raise argparse.ArgumentTypeError("color must use #RRGGBB format")

    try:
        red = int(
            value[
                HEX_COLOR_PREFIX_LENGTH:
                HEX_COLOR_PREFIX_LENGTH + HEX_COLOR_CHANNEL_LENGTH
            ],
            16,
        )
        green = int(
            value[
                HEX_COLOR_PREFIX_LENGTH + HEX_COLOR_CHANNEL_LENGTH:
                HEX_COLOR_PREFIX_LENGTH + 2 * HEX_COLOR_CHANNEL_LENGTH
            ],
            16,
        )
        blue = int(
            value[
                HEX_COLOR_PREFIX_LENGTH + 2 * HEX_COLOR_CHANNEL_LENGTH:
                COLOR_HEX_LENGTH
            ],
            16,
        )
    except ValueError as error:
        raise argparse.ArgumentTypeError("color contains non-hexadecimal digits") from error

    return red, green, blue


def parse_arguments() -> argparse.Namespace:
    """Parse and document the logo generator's command-line interface."""

    parser = argparse.ArgumentParser(
        description=(
            "Convert a PNG, JPEG, or other Pillow-supported image to "
            "src/umbc/ui_logo.cpp."
        )
    )
    parser.add_argument("image", type=Path, help="source logo image")
    parser.add_argument(
        "--output",
        type=Path,
        default=DEFAULT_OUTPUT,
        help=f"generated C++ file (default: {DEFAULT_OUTPUT})",
    )
    parser.add_argument(
        "--background",
        type=parse_color,
        default=parse_color(DEFAULT_BACKGROUND),
        metavar="#RRGGBB",
        help=(
            "solid UI background composited behind the logo "
            f"(default: {DEFAULT_BACKGROUND})"
        ),
    )
    parser.add_argument(
        "--background-tolerance",
        type=int,
        default=DEFAULT_BACKGROUND_TOLERANCE,
        metavar="VALUE",
        help=(
            "maximum RGB distance from the corner color that is removed "
            f"(default: {DEFAULT_BACKGROUND_TOLERANCE})"
        ),
    )
    parser.add_argument(
        "--keep-background",
        action="store_true",
        help=(
            "keep the source image background instead of removing "
            "matching edge pixels"
        ),
    )
    return parser.parse_args()


def remove_edge_background(image: Image.Image, tolerance: int) -> None:
    """Make connected pixels matching any corner background transparent."""

    width, height = image.size
    pixels = image.load()
    visited = [[False] * width for _ in range(height)]
    corner_positions = (
        (0, 0),
        (width - 1, 0),
        (0, height - 1),
        (width - 1, height - 1),
    )
    queue = deque(corner_positions)
    reference_colors = [pixels[x, y][:RGB_CHANNELS] for x, y in corner_positions]

    # flood only connected edge pixels so a background-colored detail inside
    # the logo is preserved
    while queue:
        x, y = queue.popleft()
        if (
            x < 0
            or y < 0
            or x >= width
            or y >= height
            or visited[y][x]
        ):
            continue

        red, green, blue, alpha = pixels[x, y]
        is_background = alpha == 0 or any(
            max(
                abs(red - reference[0]),
                abs(green - reference[1]),
                abs(blue - reference[2]),
            )
            <= tolerance
            for reference in reference_colors
        )
        if not is_background:
            continue

        visited[y][x] = True
        pixels[x, y] = (red, green, blue, 0)
        queue.extend(((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)))


def prepare_logo(
    source_path: Path,
    background: RGBPixel,
    tolerance: int,
    keep_background: bool,
) -> list[RGBPixel]:
    """Load, trim, resize, and composite a logo for the UI."""

    with Image.open(source_path) as source:
        image = source.convert("RGBA")

    if not keep_background:
        remove_edge_background(image, tolerance)

    bounds = image.getchannel("A").getbbox()
    if bounds is None:
        raise ValueError(
            "image became fully transparent; lower the background tolerance"
        )
    image = image.crop(bounds)
    image.thumbnail((CONTENT_WIDTH, CONTENT_HEIGHT), Image.Resampling.LANCZOS)

    # composite into the UI background before packing because the V5 image
    # decoder consumes opaque XRGB pixels
    canvas = Image.new(
        "RGBA",
        (LOGO_WIDTH, LOGO_HEIGHT),
        (*background, RGBA_CHANNEL_MAX),
    )
    offset = (
        (LOGO_WIDTH - image.width) // 2,
        (LOGO_HEIGHT - image.height) // 2,
    )
    canvas.alpha_composite(image, offset)

    pixel_bytes = canvas.tobytes()
    pixels: list[RGBPixel] = []
    for index in range(0, len(pixel_bytes), RGBA_CHANNELS):
        red, green, blue, alpha = pixel_bytes[index:index + RGBA_CHANNELS]
        pixels.append(
            (
                red * alpha // RGBA_CHANNEL_MAX
                + background[0]
                * (RGBA_CHANNEL_MAX - alpha)
                // RGBA_CHANNEL_MAX,
                green * alpha // RGBA_CHANNEL_MAX
                + background[1]
                * (RGBA_CHANNEL_MAX - alpha)
                // RGBA_CHANNEL_MAX,
                blue * alpha // RGBA_CHANNEL_MAX
                + background[2]
                * (RGBA_CHANNEL_MAX - alpha)
                // RGBA_CHANNEL_MAX,
            )
        )
    return pixels


def cpp_source(pixels: Sequence[RGBPixel]) -> str:
    """Build the C++ source containing the packed RGB pixels."""

    if len(pixels) != EXPECTED_PIXEL_COUNT:
        raise ValueError(
            f"expected {EXPECTED_PIXEL_COUNT} pixels, received {len(pixels)}"
        )

    values = [
        f"0x00{red:02X}{green:02X}{blue:02X}"
        for red, green, blue in pixels
    ]
    rows = [
        "    " + ", ".join(values[index:index + PIXELS_PER_LINE]) + ","
        for index in range(0, len(values), PIXELS_PER_LINE)
    ]
    return f"""/**
 * @file umbc/ui_logo.cpp
 *
 * Contains the embedded team logo used by the touchscreen UI.
 */

// standard libraries
#include <cstdint>

// local header files
#include "umbc/ui_logo.hpp"


namespace umbc {{

    const std::uint32_t ui_logo[] = {{
{chr(10).join(rows)}
    }};
}}
"""


def main() -> None:
    """Generate the UI logo source file."""

    arguments = parse_arguments()
    if (
        arguments.background_tolerance < 0
        or arguments.background_tolerance > RGBA_CHANNEL_MAX
    ):
        raise SystemExit("background tolerance must be between 0 and 255")
    if not arguments.image.is_file():
        raise SystemExit(f"source image does not exist: {arguments.image}")

    try:
        pixels = prepare_logo(
            arguments.image,
            arguments.background,
            arguments.background_tolerance,
            arguments.keep_background,
        )
        arguments.output.parent.mkdir(parents=True, exist_ok=True)
        arguments.output.write_text(
            cpp_source(pixels),
            encoding="ascii",
            newline="\n",
        )
    except (OSError, ValueError) as error:
        raise SystemExit(f"could not generate logo: {error}") from error

    print(f"generated {arguments.output} ({LOGO_WIDTH}x{LOGO_HEIGHT})")


if __name__ == "__main__":
    main()
