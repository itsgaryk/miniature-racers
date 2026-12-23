"""Command line for the importer.

    python3 -m importer install SOURCE FOLDER   take the game's files from your own copy
    python3 -m importer list FILE...            show the chunks in each file
    python3 -m importer check FILE...           read every chunk and report errors
    python3 -m importer export FILE OUTPUT_DIR  write PNG, OBJ, WAV and JSON files
"""
import argparse
import collections
import os
import sys
from pathlib import Path

from . import export
from .binary import FormatError
from .container import is_car_file, read_cars, read_chunks
from .disc import SourceError, open_source
from .formats import READERS
from .install import REGISTRY_FILE, install, read_file_list, registry_text
from .video import read_video

MODEL_TAGS = {"OBJT", "PSHD", "SHAD"}
JSON_TAGS = {"ANIM", "BOBJ", "CAMP", "COLL", "CRED", "FMAK", "IPOS", "MARK", "SHET"}


def read_groups(path):
    """Return the chunks of a file as (group name, chunks) pairs. Only CARS.BIN has groups."""
    data = path.read_bytes()
    if is_car_file(data):
        return [(f"car_{i:02d}", chunks) for i, chunks in enumerate(read_cars(data))]
    return [("", read_chunks(data))]


def list_chunks(paths):
    for path in paths:
        print(path)
        for group, chunks in read_groups(path):
            seen = collections.Counter()
            for chunk in chunks:
                prefix = f"{group} " if group else ""
                print(f"  {prefix}{chunk.tag}[{seen[chunk.tag]}] {len(chunk.data)} bytes")
                seen[chunk.tag] += 1


def check(paths):
    good = collections.Counter()
    errors = videos = 0
    for path in paths:
        try:
            if path.suffix.lower() == ".smk":
                read_video(path.read_bytes())
                videos += 1
                continue
            groups = read_groups(path)
        except FormatError as error:
            print(f"{path}: {error}", file=sys.stderr)
            errors += 1
            continue
        for chunk in (chunk for _, chunks in groups for chunk in chunks):
            try:
                if chunk.tag not in READERS:
                    raise FormatError("unknown tag")
                READERS[chunk.tag](chunk.data)
                good[chunk.tag] += 1
            except FormatError as error:
                print(f"{path}: {chunk.tag} at {chunk.offset:#x}: {error}", file=sys.stderr)
                errors += 1
    for tag, count in sorted(good.items()):
        print(f"{tag} {count}")
    print(f"{sum(good.values())} chunks and {videos} videos read, {errors} errors")
    return 1 if errors else 0


def find_palette(groups):
    for _, chunks in groups:
        for chunk in chunks:
            if chunk.tag == "PALE":
                return READERS["PALE"](chunk.data)
    return None


def export_file(path, output, palette_path):
    groups = read_groups(path)
    palette = find_palette(read_groups(palette_path) if palette_path else groups)
    # Page numbers in CARS.BIN carry on from one car to the next.
    first_page = 0
    for group, chunks in groups:
        export_chunks(chunks, output / group, palette, first_page)
        first_page += sum(chunk.tag == "PAGE" for chunk in chunks)


def export_chunks(chunks, folder, palette, first_page):
    folder.mkdir(parents=True, exist_ok=True)
    if palette is None and any(chunk.tag == "PAGE" for chunk in chunks):
        raise FormatError("the file has no palette of its own: pass a track file with --palette")
    seen = collections.Counter()
    models = []
    for chunk in chunks:
        index = seen[chunk.tag]
        seen[chunk.tag] += 1
        name = f"{chunk.tag.lower()}_{index:02d}"
        value = READERS[chunk.tag](chunk.data)
        if chunk.tag == "PAGE":
            for transparent in (False, True):
                (folder / export.page_name(first_page + index, transparent)).write_bytes(
                    export.encode_png(export.PAGE_SIZE, export.PAGE_SIZE, value, palette,
                                      transparent))
        elif chunk.tag in MODEL_TAGS and value:
            models.append(value)
            (folder / f"{name}.obj").write_text(export.model_to_obj(value, "materials.mtl"))
        elif chunk.tag == "SAMP" and value:
            export.write_wav(folder / f"{name}.wav", value)
        elif chunk.tag in JSON_TAGS:
            (folder / f"{name}.json").write_text(export.to_json(value))
    if models:
        (folder / "materials.mtl").write_text(export.material_library(models, palette))


def install_game(source_path, folder, with_music, windows_folder):
    files = read_file_list()
    with open_source(source_path) as source:
        report = install(source, folder, files, with_music)
    for name in report.missing:
        print(f"missing: {name}", file=sys.stderr)
    for name in report.different:
        print(f"not the known version, left out: {name}", file=sys.stderr)
    print(f"{report.written} of {len(files)} game files and {report.music} music tracks "
          f"written to {folder}")
    if with_music and not report.music:
        print("No music: it is only on the disc's audio tracks, so use an image with a .cue file.")
    if windows_folder:
        (folder / REGISTRY_FILE).write_text(registry_text(windows_folder), encoding="utf-16",
                                            newline="")
        print(f"Open {REGISTRY_FILE} on Windows to tell the game where its files are.")
    return 1 if report.missing or report.different else 0


def main():
    parser = argparse.ArgumentParser(prog="python3 -m importer")
    commands = parser.add_subparsers(dest="command", required=True)
    command = commands.add_parser("install", help="take the game's files from your own copy")
    command.add_argument("source", type=Path,
                         help="a .cue, .img, .bin or .iso, a .zip of one, or the disc's folder")
    command.add_argument("folder", type=Path, help="where to put the files")
    command.add_argument("--no-music", action="store_true", help="leave out the music")
    command.add_argument("--windows-folder",
                         help=f"the folder's full path on Windows, for {REGISTRY_FILE}")
    for name, text in (("list", "show the chunks in each file"),
                       ("check", "read every chunk and report errors")):
        command = commands.add_parser(name, help=text)
        command.add_argument("files", type=Path, nargs="+")
    command = commands.add_parser("export", help="write PNG, OBJ, WAV and JSON files")
    command.add_argument("file", type=Path)
    command.add_argument("output", type=Path)
    command.add_argument("--palette", type=Path, help="take the palette from this file")
    args = parser.parse_args()
    try:
        if args.command == "install":
            windows_folder = args.windows_folder
            if windows_folder is None and os.name == "nt":
                windows_folder = str(args.folder.resolve())
            return install_game(args.source, args.folder, not args.no_music, windows_folder)
        if args.command == "list":
            list_chunks(args.files)
        elif args.command == "check":
            return check(args.files)
        else:
            export_file(args.file, args.output, args.palette)
    except (FormatError, SourceError, OSError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
