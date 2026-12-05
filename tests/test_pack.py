import struct
import tempfile
import unittest
from pathlib import Path
from tools.pack_cameras import pack, HEADER, RECORD

class PackTests(unittest.TestCase):
    def test_layout(self):
        with tempfile.TemporaryDirectory() as root:
            p = Path(root) / "data.bin"
            self.assertEqual(pack("data/synthetic.csv", p), 5)
            data = p.read_bytes()
            self.assertEqual(len(data), 88)
            self.assertEqual(HEADER.unpack_from(data), (b"USW1", 5))
            records = list(RECORD.iter_unpack(data[8:]))
            self.assertEqual([r[0] for r in records], [3, 2, 4, 1, 5])
            self.assertEqual(records[2][3], 65535)
    def test_reject_invalid(self):
        for row in ("1,nan,0,0,60", "1,91,0,0,60", "1,0,0,360,60", "0,0,0,0,60", "1,0,0,0,201", "1,0,0,0,60\n1,0,0,0,60"):
            with self.subTest(row=row), tempfile.TemporaryDirectory() as root:
                s, p = Path(root)/"in.csv", Path(root)/"out.bin"
                s.write_text("id,lat,lon,heading,limit\n"+row+"\n")
                with self.assertRaises(ValueError):
                    pack(s,p)
                self.assertFalse(p.exists())
