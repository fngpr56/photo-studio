"""Exercise the built application without touching the user's orders.csv."""
from pathlib import Path
import subprocess
import tempfile
import unittest


BINARY = Path(__file__).resolve().parents[1] / "executions" / "photo-studio"


class StudioTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.addCleanup(self.directory.cleanup)
        self.root = Path(self.directory.name)
        self.data = self.root / "orders.csv"

    def run_studio(self, inputs, status=0):
        result = subprocess.run(
            [str(BINARY)], input=inputs, text=True, capture_output=True,
            cwd=self.root, timeout=5,
        )
        self.assertEqual(result.returncode, status, result.stdout + result.stderr)
        return result.stdout + result.stderr

    def test_create_complete_pay_save_reload(self):
        output = self.run_studio("1\nSmith\n1\n2\n10.02\n5\n1\n4\n1\n5\n1\n20\n7\n0\n")
        self.assertIn("must be completed before payment", output)
        self.assertIn("Change: 7.47 EUR", output)
        self.assertIn("Saved 1 orders.", output)
        self.assertEqual(self.data.read_text(), "1,Smith,1,1,1002,1253,1,1\n")
        output = self.run_studio("2\n6\n0\n")
        self.assertIn("Customer: Smith", output)
        self.assertIn("Revenue received: 12.53 EUR", output)

    def test_growth_and_limit(self):
        output = self.run_studio("1\nSmith\n1\n1\n1\n" * 100 + "1\n0\n")
        self.assertIn("Capacity: 2 -> 4", output)
        self.assertIn("Order limit reached.", output)
        self.assertEqual(len(self.data.read_text().splitlines()), 100)

    def test_import_high_id_and_allocate_next_id(self):
        self.data.write_text("500,Imported,2,0,100,100,0,0\n")
        output = self.run_studio("3\n500\n4\n500\n5\n500\n1\n1\nNext\n1\n1\n2\n0\n")
        self.assertIn("Payment accepted for order 500", output)
        self.assertIn("Order ID: 501", output)
        self.assertEqual(self.data.read_text().splitlines()[1], "501,Next,1,0,200,200,0,0")

    def test_invalid_rows_and_row_recovery(self):
        self.data.write_bytes(
            b"1,Valid,1,0,100,100,0,0\r\n"
            b"1,Duplicate,1,0,100,100,0,0\n"
            b"2,WrongPrice,1,1,100,100,0,0\n"
            b"3,UncompletedPaid,1,0,100,100,0,1\n"
            b"4,Nul\x00Name,1,0,100,100,0,0\n"
            + b"x" * 2000 + b"\n"
            b"2147483648,Overflow,1,0,100,100,0,0\n"
            b"5,Extra,1,0,100,100,0,0,extra\n"
            b"6,Last,2,1,1,1,0,0"
        )
        output = self.run_studio("6\n0\n")
        self.assertEqual(output.count("skipped."), 7)
        self.assertIn("Total orders: 2", output)
        self.assertEqual(len(self.data.read_text().splitlines()), 2)

    def test_failed_load_does_not_replace_data(self):
        original = "".join(f"{i},Name,1,0,100,100,0,0\n" for i in range(1, 102))
        self.data.write_text(original)
        self.assertIn("Load failed", self.run_studio("", status=1))
        self.assertEqual(self.data.read_text(), original)
        self.assertFalse((self.root / "orders.csv.tmp").exists())

    def test_eof_during_order_keeps_only_complete_orders(self):
        for partial in ("", "1\n", "1\nPartial\n", "1\nPartial\n1\n", "1\nPartial\n1\n2\n"):
            with self.subTest(partial=partial):
                self.run_studio("1\nSaved\n1\n1\n1\n" + partial)
                self.assertEqual(len(self.data.read_text().splitlines()), 1)
                self.data.unlink()

    def test_existing_temporary_file_is_preserved(self):
        original = "1,Saved,1,0,100,100,0,0\n"
        self.data.write_text(original)
        temporary = self.root / "orders.csv.tmp"
        temporary.write_text("do not overwrite")
        output = self.run_studio("0\n3\n2\n", status=1)
        self.assertIn("Customer: Saved", output)
        self.assertIn("Exiting without saving", output)
        self.assertEqual(self.data.read_text(), original)
        self.assertEqual(temporary.read_text(), "do not overwrite")
        self.run_studio("", status=1)  # EOF must not loop on a failed save.

    def test_unreadable_data_path_does_not_save(self):
        self.data.symlink_to(".", target_is_directory=True)
        # Reading a directory fails before the application can save.
        self.assertIn("Load failed", self.run_studio("0\n", status=1))
        self.assertFalse((self.root / "orders.csv.tmp").exists())

    def test_integer_overflow_is_rejected(self):
        output = self.run_studio("999999999999999999999999\n0\n")
        self.assertIn("Invalid input", output)
        self.assertEqual(self.data.read_text(), "")


if __name__ == "__main__":
    unittest.main()
