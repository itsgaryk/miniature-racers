"""Read files and music from the player's own copy: a disc image, a zip of one, or a folder."""
import mmap
import re
import shutil
import tempfile
import zipfile
from contextlib import contextmanager
from dataclasses import dataclass
from pathlib import Path

from .binary import FormatError, Reader

RAW_SECTOR = 2352
SECTOR_DATA = 2048
SECTORS_PER_SECOND = 75
SYNC = b"\0" + b"\xff" * 10 + b"\0"
IMAGE_SUFFIXES = (".cue", ".img", ".bin", ".iso")
MAX_FOLDER_DEPTH = 16


class SourceError(Exception):
    """The player's copy could not be opened."""


@dataclass
class MusicTrack:
    number: int
    image: Path
    start: int  # byte offsets in the image
    end: int

    @property
    def seconds(self):
        return (self.end - self.start) / RAW_SECTOR / SECTORS_PER_SECOND


class FolderSource:
    """A mounted disc or a folder copied from one. File names match in any case."""

    def __init__(self, folder):
        self.music = []
        self._files = {path.relative_to(folder).as_posix().upper(): path
                       for path in sorted(folder.rglob("*")) if path.is_file()}

    def read(self, name):
        """Return the contents of a file, or None if it is not there."""
        path = self._files.get(name.upper())
        return path.read_bytes() if path else None


class DiscSource:
    """An ISO 9660 disc image with 2,048-byte or raw 2,352-byte sectors."""

    def __init__(self, image, music):
        self.music = music
        if len(image) < 17 * SECTOR_DATA:
            raise FormatError("the image is too small to be a disc")
        self._image = image
        if image[:len(SYNC)] == SYNC:
            self._sector_size = RAW_SECTOR
            self._data_offset = 16 if image[15] == 1 else 24  # mode 1, or mode 2 form 1
        else:
            self._sector_size = SECTOR_DATA
            self._data_offset = 0
        descriptor = self._extent(16, SECTOR_DATA)
        if descriptor[:6] != b"\x01CD001":
            raise FormatError("the image has no ISO 9660 file system")
        self._files = {}
        self._list_folder(*self._location(descriptor[156:190]), "", 0)

    @staticmethod
    def _location(record):
        reader = Reader(record)
        reader.bytes(2)
        sector, _, size = reader.unpack("I4sI")
        return sector, size

    def _extent(self, sector, size):
        count = -(-size // SECTOR_DATA)
        starts = range(sector * self._sector_size + self._data_offset,
                       (sector + count) * self._sector_size, self._sector_size)
        data = b"".join(self._image[start:start + SECTOR_DATA] for start in starts)
        if len(data) != count * SECTOR_DATA:
            raise FormatError("the disc image is cut short")
        return data[:size]

    def _list_folder(self, sector, size, prefix, depth):
        if depth > MAX_FOLDER_DEPTH:
            raise FormatError("the disc's folders are nested too deeply")
        data = self._extent(sector, size)
        offset = 0
        while offset < size:
            length = data[offset]
            if length == 0:  # records do not cross sectors, so go to the next one
                offset = (offset // SECTOR_DATA + 1) * SECTOR_DATA
                continue
            record = data[offset:offset + length]
            offset += length
            if len(record) < 34:
                raise FormatError("damaged folder on the disc")
            name = record[33:33 + record[32]]
            if name in (b"\0", b"\1"):  # this folder and its parent
                continue
            path = prefix + name.decode("cp1252", "replace").split(";")[0].upper()
            if record[25] & 2:
                self._list_folder(*self._location(record), path + "/", depth + 1)
            else:
                self._files[path] = self._location(record)

    def read(self, name):
        """Return the contents of a file, or None if it is not there."""
        location = self._files.get(name.upper())
        return self._extent(*location) if location else None


def read_cue(cue):
    """Return the path of the data track's image and the list of music tracks."""
    entries = []  # (track number, type, image, {index number: byte offset})
    image = None
    for line in cue.read_text(encoding="utf-8", errors="replace").splitlines():
        line = line.strip()
        if match := re.match(r'FILE\s+(?:"(.+)"|(\S+))\s+BINARY$', line, re.I):
            # Only the file name counts: the images sit next to the cue sheet.
            image = cue.parent / re.split(r"[\\/]", match[1] or match[2])[-1]
            if not image.is_file():
                raise SourceError(f"{cue.name} names {image.name}, which is not next to it")
        elif match := re.match(r"TRACK\s+(\d+)\s+(\S+)$", line, re.I):
            if image is None:
                raise SourceError(f"{cue.name} has a track before its first image")
            entries.append((int(match[1]), match[2].upper(), image, {}))
        elif match := re.match(r"INDEX\s+(\d+)\s+(\d+):(\d+):(\d+)$", line, re.I):
            if not entries:
                raise SourceError(f"{cue.name} has an index before its first track")
            index, minutes, seconds, frames = map(int, match.groups())
            sector = (minutes * 60 + seconds) * SECTORS_PER_SECOND + frames
            entries[-1][3][index] = sector * RAW_SECTOR
    data_images = [image for _, kind, image, _ in entries if kind != "AUDIO"]
    if not data_images:
        raise SourceError(f"{cue.name} has no data track")

    music = []
    for position, (number, kind, image, indexes) in enumerate(entries):
        if kind != "AUDIO":
            continue
        end = image.stat().st_size
        following = entries[position + 1] if position + 1 < len(entries) else None
        if following and following[2] == image and following[3]:
            end = min(end, min(following[3].values()))
        if 1 not in indexes or indexes[1] >= end:
            raise SourceError(f"{cue.name}: track {number} is outside {image.name}")
        music.append(MusicTrack(number, image, indexes[1], end))
    return data_images[0], music


def find_image(folder):
    """Return the cue sheet or disc image in a folder, or None."""
    files = sorted(path for path in folder.iterdir() if path.is_file())
    for suffix in IMAGE_SUFFIXES:
        found = [path for path in files if path.suffix.lower() == suffix]
        if len(found) > 1:
            raise SourceError(f"{folder} has several {suffix} files: name one of them")
        if found:
            return found[0]
    return None


def unpack_images(archive, folder):
    """Extract only the disc images from a zip, without the folders they are in."""
    try:
        with zipfile.ZipFile(archive) as contents:
            for item in contents.infolist():
                name = re.split(r"[\\/]", item.filename)[-1]
                if Path(name).suffix.lower() not in IMAGE_SUFFIXES:
                    continue
                if (folder / name).exists():
                    raise SourceError(f"{archive.name} holds more than one {name}")
                with contents.open(item) as source, open(folder / name, "wb") as target:
                    shutil.copyfileobj(source, target, 1 << 20)
    except zipfile.BadZipFile as error:
        raise SourceError(f"{archive.name} is damaged: {error}") from error


@contextmanager
def open_source(path):
    """Open a cue sheet, a disc image, a zip of them, a mounted disc or a copied folder."""
    if not path.exists():
        raise SourceError(f"{path} does not exist")
    if path.is_file() and path.suffix.lower() == ".zip":
        with tempfile.TemporaryDirectory(prefix="mm3-import-") as folder:
            unpack_images(path, Path(folder))
            image = find_image(Path(folder))
            if image is None:
                raise SourceError(f"{path.name} holds no disc image")
            with open_source(image) as source:
                yield source
        return
    if path.is_dir():
        if any(entry.is_dir() and entry.name.upper() == "LEVELS" for entry in path.iterdir()):
            yield FolderSource(path)
            return
        image = find_image(path)
        if image is None:
            raise SourceError(f"{path} has neither the game's LEVELS folder nor a disc image")
        path = image
    music = []
    if path.suffix.lower() == ".cue":
        path, music = read_cue(path)
    elif path.with_suffix(".cue").is_file():
        path, music = read_cue(path.with_suffix(".cue"))
    if path.stat().st_size == 0:
        raise SourceError(f"{path.name} is empty")
    with open(path, "rb") as file, \
            mmap.mmap(file.fileno(), 0, access=mmap.ACCESS_READ) as image:
        yield DiscSource(image, music)
