"""Minimal ELF32 little-endian reader: sections and symbols (no dependencies)."""
import struct


class Elf:
    def __init__(self, path):
        d = open(path, "rb").read()
        self.data = d
        (shoff,) = struct.unpack_from("<I", d, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
        self.sections = []
        for i in range(shnum):
            name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack_from(
                "<IIIIIIIIII", d, shoff + i * shentsize)
            self.sections.append(dict(name_off=name, type=typ, flags=flags, addr=addr,
                                      off=off, size=size, link=link, entsize=entsize))
        strsec = self.sections[shstrndx]
        for s in self.sections:
            s["name"] = self._str(strsec, s["name_off"])
        self.symbols = []
        for s in self.sections:
            if s["type"] != 2:  # SHT_SYMTAB
                continue
            strtab = self.sections[s["link"]]
            for j in range(s["size"] // 16):
                name, value, size, info, other, shndx = struct.unpack_from(
                    "<IIIBBH", d, s["off"] + j * 16)
                self.symbols.append(dict(name=self._str(strtab, name), value=value, size=size,
                                         type=info & 0xF, bind=info >> 4, shndx=shndx))

    def _str(self, sec, off):
        d = self.data
        start = sec["off"] + off
        end = d.index(b"\0", start)
        return d[start:end].decode("ascii", "replace")

    def section(self, name):
        for s in self.sections:
            if s["name"] == name:
                return s
        raise KeyError(name)

    def section_bytes(self, name):
        s = self.section(name)
        return s["addr"], self.data[s["off"]:s["off"] + s["size"]]
