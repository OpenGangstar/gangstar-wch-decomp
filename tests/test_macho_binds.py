import unittest

from tools.macho import MachOError, MachOFile, Segment


def image() -> MachOFile:
    result = MachOFile("test", b"")
    result.segments = [Segment("__TEXT", 0x1000, 0x1000, 0, 0x1000),
                       Segment("__DATA", 0x2000, 0x1000, 0x1000, 0x1000)]
    return result


class BindTests(unittest.TestCase):
    def test_single_and_scaled_binds(self):
        # ordinal 1, symbol "_f", pointer, __DATA+0x10; bind, skip two words, bind
        stream = b"\x11\x40_f\0\x51\x71\x10\xb2\x90\x00"
        mach = image()
        mach._read_binds(stream)
        self.assertEqual(mach.binds, {0x2010: ("_f", 0), 0x201C: ("_f", 0)})

    def test_repeated_bind_with_addend(self):
        # addend -4; three binds, each skipping one word
        stream = b"\x40_g\0\x60\x7c\x71\x00\xc0\x03\x04"
        mach = image()
        mach._read_binds(stream)
        self.assertEqual(mach.binds, {0x2000: ("_g", -4), 0x2008: ("_g", -4), 0x2010: ("_g", -4)})

    def test_unknown_opcode_is_an_error(self):
        with self.assertRaises(MachOError):
            image()._read_binds(b"\xd0")


if __name__ == "__main__":
    unittest.main()
