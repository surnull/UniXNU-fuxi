#!/usr/bin/env python3
"""Append verified VerifiedRoot (.vroot) hash tables to a SHNGROOT userdata-root.img.

Reads windows from the existing SHNGROOT v1 header, hashes every 4096-byte block,
checks both image_sha256 and hash_table_sha256 against scripts/policies/<os>/<name>/,
appends each 1 MiB-aligned <name>.vroot object, and upgrades the manifest header to v2.
"""
import argparse
import hashlib
import json
import struct
from pathlib import Path

MIB = 1 << 20
BLK = 4096


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path, help="Path to raw userdata-root.img")
    parser.add_argument("policy_dir", type=Path, help="Path to scripts/policies/<os_profile>")
    args = parser.parse_args()

    image = args.image
    policy_dir = args.policy_dir

    with image.open("r+b") as f:
        header = f.read(BLK)
        magic, ver, count, total = struct.unpack_from("<8sIIQ", header, 0)
        if magic != b"SHNGROOT":
            raise SystemExit(f"unexpected magic: {magic!r}")
        if ver != 1:
            print(f"SHNGROOT already v{ver} (count={count}), skipping")
            return
        if hashlib.sha256(header[:4064]).digest() != header[4064:4096]:
            raise SystemExit("SHNGROOT manifest sha256 mismatch")

        windows = []
        for i in range(count):
            name_b, off, sz, bsz, flags, sha_b, _ = struct.unpack_from(
                "<32sQQII32s40s", header, 24 + 128 * i
            )
            name = name_b.split(b"\0", 1)[0].decode()
            windows.append((name, off, sz, bsz, flags, sha_b))

        cursor = (total + MIB - 1) // MIB * MIB
        obj_entries = []
        for name, off, sz, bsz, flags, sha_b in windows:
            pdir = policy_dir / name
            if not (pdir / "manifest.header.bin").is_file():
                print(f"no policy header for window {name}, skipping")
                continue
            ver_json = json.loads((pdir / "verification.json").read_text())
            hdr_bin = (pdir / "manifest.header.bin").read_bytes()
            if len(hdr_bin) != 544:
                raise SystemExit(f"{name}: expected 544-byte manifest.header.bin, got {len(hdr_bin)}")
            (
                h_magic, _h_ver, _h_sz, h_blk, _h_flags, h_img_sz,
                h_cnt, _h_uuid, h_img_sha, h_tbl_sha, _h_key_sha, _h_gen,
            ) = struct.unpack_from("<8s4I2Q16s32s32s32sQ", hdr_bin, 0)
            if h_magic != b"VROOT01\0" or h_blk != BLK or h_img_sz != sz:
                raise SystemExit(f"{name}: manifest header mismatch (size={sz} vs {h_img_sz})")
            if h_img_sha != sha_b or h_img_sha.hex() != ver_json["image_sha256"]:
                raise SystemExit(f"{name}: image sha256 mismatch vs policy")

            print(f"Hashing {name} ({h_cnt} x 4 KiB blocks)...")
            img_h = hashlib.sha256()
            tbl_h = hashlib.sha256()
            table = bytearray()
            f.seek(off)
            rem = sz
            nblk = 0
            while rem:
                chunk = f.read(min(4 * MIB, rem))
                if not chunk:
                    raise SystemExit(f"{name}: short read with {rem} bytes left")
                img_h.update(chunk)
                for pos in range(0, len(chunk), BLK):
                    d = hashlib.sha256(chunk[pos : pos + BLK]).digest()
                    tbl_h.update(d)
                    table.extend(d)
                    nblk += 1
                rem -= len(chunk)
            if nblk != h_cnt:
                raise SystemExit(f"{name}: block count mismatch {nblk} vs {h_cnt}")
            if img_h.digest() != h_img_sha:
                raise SystemExit(f"{name}: computed image sha256 mismatch")
            if tbl_h.digest() != h_tbl_sha:
                raise SystemExit(f"{name}: computed hash table sha256 mismatch")

            obj_name = f"{name}.vroot"
            padded_sz = (len(table) + MIB - 1) // MIB * MIB
            f.seek(cursor)
            f.write(table)
            if padded_sz > len(table):
                f.write(bytes(padded_sz - len(table)))
            obj_entries.append((obj_name, cursor, len(table), tbl_h.digest()))
            print(f"  OK {obj_name}: {len(table)} bytes at {cursor:#x}")
            cursor += padded_sz

        if not obj_entries:
            print("No .vroot objects added")
            return
        if len(windows) + len(obj_entries) > 8:
            raise SystemExit("SHNGROOT manifest supports at most 8 entries")

        new_hdr = bytearray(BLK)
        new_hdr[0:8] = b"SHNGROOT"
        struct.pack_into("<IIQ", new_hdr, 8, 2, len(windows) + len(obj_entries), cursor)
        idx = 0
        for name, off, sz, _bsz, _flags, sha_b in windows:
            struct.pack_into("<32sQQII32s40s", new_hdr, 24 + 128 * idx, name.encode(), off, sz, 512, 1, sha_b, bytes(40))
            idx += 1
        for obj_name, off, sz, sha_b in obj_entries:
            struct.pack_into("<32sQQII32s40s", new_hdr, 24 + 128 * idx, obj_name.encode(), off, sz, 4096, 3, sha_b, bytes(40))
            idx += 1
        new_hdr[4064:4096] = hashlib.sha256(bytes(new_hdr[:4064])).digest()
        f.seek(0)
        f.write(new_hdr)
        print(f"Updated SHNGROOT to v2: {len(windows)} windows + {len(obj_entries)} objects, total={cursor} bytes")


if __name__ == "__main__":
    main()
