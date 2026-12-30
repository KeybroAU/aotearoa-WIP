"""Reads and writes DayZ's .anm animation files (SET6). Plain Python, so it also runs on the build PC.

    python anm.py some.anm            lists the bones and checks that the file is understood

A file holds, for every bone, up to three sets of keys, stored in the order position, scale, rotation.
A set is the frame number of every key, then the keys, each number as 16 bits between a low and a high
value. Rotations are x, y, z, w and relative to the parent bone. Bones point along their own x axis,
and the animal faces +z with its left side at -x. EntityPosition is what moves the animal along: it is
turned half around, so forward is -z there.
"""
import struct
import sys

SIZES = (3, 4, 3)          # numbers per position, rotation and scale key
ORDER = (0, 2, 1)          # how the sets follow each other in the file


class Bone:
    def __init__(self, name, flags=0, pos=(), rot=(), scale=((1.0, 1.0, 1.0),)):
        self.name, self.flags = name, flags
        self.keys = [list(pos), list(rot), list(scale)]
        self.times = [None, None, None]

    def at(self, kind, frame):
        """The key at a frame, or the last one before it."""
        keys, times = self.keys[kind], self.times[kind]
        if not keys:
            return None
        if times is None:
            return keys[min(frame, len(keys) - 1)]
        return keys[max(i for i, t in enumerate(times) if t <= frame or i == 0)]


def read(path):
    data = open(path, "rb").read()
    if data[:4] != b"FORM" or data[8:16] != b"ANIMSET6":
        raise ValueError(f"{path} is not a SET6 animation")
    chunks, i = {}, 20
    while i + 8 <= len(data):
        size = struct.unpack(">I", data[i + 4:i + 8])[0]
        chunks[data[i:i + 4]] = data[i + 8:i + 8 + size]
        i += 8 + size
    fps = struct.unpack("<I", chunks[b"FPS\0"])[0]
    head, body, bones, i, o = chunks[b"HEAD"], chunks[b"DATA"], [], 0, 0
    frames = 0
    while i < len(head):
        *scale, frames, a, b, c, flags, n = struct.unpack("<6f4HBB", head[i:i + 34])
        bone = Bone(head[i + 34:i + 34 + n].decode("ascii"), flags)
        i += 34 + n
        for kind in ORDER:
            count = (a, b, c)[kind]
            low, span, k = scale[kind * 2], scale[kind * 2 + 1], SIZES[kind]
            bone.times[kind] = struct.unpack(f"<{count}H", body[o:o + count * 2])
            o += count * 2
            raw = struct.unpack(f"<{count * k}H", body[o:o + count * k * 2])
            o += count * k * 2
            bone.keys[kind] = [tuple(low + span * v / 65535 for v in raw[j:j + k]) for j in range(0, len(raw), k)]
        bones.append(bone)
    if o != len(body):
        raise ValueError(f"{path}: read {o} of {len(body)} bytes of keys")
    return fps, frames, bones, chunks.get(b"EVNT", b"")


def write(path, fps, frames, bones, events=b""):
    head, body = b"", b""
    for bone in bones:
        ranges, counts, sets = [], [], []
        for kind in range(3):
            keys = bone.keys[kind]
            times = bone.times[kind] if bone.times[kind] is not None else range(len(keys))
            values = [v for key in keys for v in key]
            low, span = (min(values), max(values) - min(values)) if values else (0.0, 0.0)
            ranges += [low, span]
            counts.append(len(keys))
            sets.append(struct.pack(f"<{len(keys)}H", *times)
                        + struct.pack(f"<{len(values)}H", *(round((v - low) / span * 65535) if span else 0 for v in values)))
        body += b"".join(sets[kind] for kind in ORDER)
        name = bone.name.encode("ascii")
        head += struct.pack("<6f4HBB", *ranges, frames, *counts, bone.flags, len(name)) + name

    def chunk(tag, data):
        return tag + struct.pack(">I", len(data)) + data

    inner = chunk(b"FPS\0", struct.pack("<I", fps)) + chunk(b"HEAD", head) + chunk(b"DATA", body) + chunk(b"EVNT", events)
    inner = b"ANIM" + chunk(b"SET6", inner)
    open(path, "wb").write(b"FORM" + struct.pack(">I", len(inner)) + inner)


if __name__ == "__main__":
    fps, frames, bones, events = read(sys.argv[1])
    print(fps, "fps", frames, "frames", len(bones), "bones", len(events), "bytes of events")
    for bone in bones:
        off = max([abs(sum(v * v for v in key) - 1) for key in bone.keys[1]] or [0])
        print(bone.name, bone.flags, [len(k) for k in bone.keys], "worst rotation error %.4f" % off)
