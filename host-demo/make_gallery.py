#!/usr/bin/env python3
"""Lay out actual filter output from the native C executable."""

import argparse
from pathlib import Path
import subprocess

from PIL import Image, ImageDraw, ImageFont, ImageOps


FILTERS = (
    "Gaussian blur 3x3",
    "Sharpen 3x3",
    "Grayscale emboss 3x3",
    "Sobel 3x3",
    "Gaussian blur 5x5",
    "Sharpen 5x5",
    "Grayscale emboss 5x5",
    "Sobel 5x5",
    "Negative",
    "Grayscale",
    "Threshold (127)",
    "Automatic contrast",
)

BACKGROUND = "#f4f3ef"
INK = "#162c2e"
SECONDARY = "#425956"
PANEL = "#ffffff"
EDGE = "#d7ddda"


def draw_tile(canvas, image, label, x, y, width, height):
    draw = ImageDraw.Draw(canvas)
    draw.rounded_rectangle(
        (x, y, x + width - 1, y + height - 1), radius=9, fill=PANEL, outline=EDGE
    )
    draw.text((x + 12, y + 11), label, font=ImageFont.load_default(size=17), fill=INK)
    thumb = ImageOps.contain(image, (width - 20, height - 50), Image.Resampling.LANCZOS)
    canvas.paste(
        thumb, (x + (width - thumb.width) // 2, y + 37 + (height - 50 - thumb.height) // 2)
    )


def tile_height(image, width, max_image_height):
    scaled_height = round((width - 20) * image.height / image.width)
    return 50 + max(1, min(scaled_height, max_image_height))


def render_gallery(original, outputs):
    gap, width, margin = 14, 280, 22
    height = tile_height(original, width, 251)
    intro_height = max(height, 180)
    canvas_width = 4 * width + 3 * gap + 2 * margin
    canvas_height = intro_height + 3 * (height + gap) + 2 * margin
    canvas = Image.new("RGB", (canvas_width, canvas_height), BACKGROUND)
    draw_tile(canvas, original, "Original input", margin,
              margin + (intro_height - height) // 2, width, height)
    draw = ImageDraw.Draw(canvas)
    title_x = margin + width + 2 * gap
    title_y = margin + (intro_height - 145) // 2
    draw.text((title_x, title_y), "DTEK-V filter gallery",
              font=ImageFont.load_default(size=44), fill=INK)
    draw.multiline_text(
        (title_x, title_y + 60),
        "Each filter starts from the same input.\n"
        "The labels match the switch values on the board.\n"
        "Computer run using the original C filters.",
        font=ImageFont.load_default(size=21),
        fill=SECONDARY,
        spacing=10,
    )

    for index, (label, frame) in enumerate(zip(FILTERS, outputs)):
        row, column = divmod(index, 4)
        draw_tile(canvas, frame, f"{index:02}  {label}", margin + column * (width + gap),
                  margin + intro_height + gap + row * (height + gap), width, height)
    return canvas


def render_preview(original, outputs):
    gap, width, margin = 12, 208, 16
    height = tile_height(original, width, 194)
    canvas = Image.new("RGB", (4 * width + 3 * gap + 2 * margin, height + 2 * margin), BACKGROUND)
    tiles = [
        ("Original input", original),
        ("06  Emboss 5x5", outputs[6]),
        ("03  Sobel 3x3", outputs[3]),
        ("10  Threshold (127)", outputs[10]),
    ]
    for index, (label, frame) in enumerate(tiles):
        draw_tile(canvas, frame, label, margin + index * (width + gap), margin, width, height)
    return canvas


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path, help="Image to use for all 12 operations")
    parser.add_argument("output", type=Path, help="Path for the full gallery image")
    parser.add_argument("--preview", type=Path, help="Optional path for a four-panel preview")
    args = parser.parse_args()

    files = [args.input.resolve(), args.output.resolve()]
    if args.preview:
        files.append(args.preview.resolve())
    if len(files) != len(set(files)):
        parser.error("Choose different paths for the input, gallery and preview.")

    executable = Path(__file__).with_name("filter-gallery")
    if not executable.is_file():
        parser.error("Build the native runner from the repository root with 'make host-demo'.")

    try:
        with Image.open(args.input) as source:
            original = ImageOps.exif_transpose(source).convert("RGB")
        if min(original.size) < 5 or original.width * original.height * 3 > 16_776_960:
            parser.error("Use an image of at least 5×5 pixels that fits the board's RGB buffer.")
        pixels = original.tobytes()
        completed = subprocess.run(
            [str(executable.resolve()), str(original.width), str(original.height)],
            input=pixels,
            capture_output=True,
            check=True,
        )
        if len(completed.stdout) != len(pixels) * len(FILTERS):
            parser.error("The C runner did not return 12 complete RGB frames.")
        outputs = [
            Image.frombytes("RGB", original.size, completed.stdout[start:start + len(pixels)])
            for start in range(0, len(completed.stdout), len(pixels))
        ]
        render_gallery(original, outputs).save(args.output)
        if args.preview:
            render_preview(original, outputs).save(args.preview)
    except subprocess.CalledProcessError as error:
        parser.error(error.stderr.decode(errors="replace").strip())
    except OSError as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
