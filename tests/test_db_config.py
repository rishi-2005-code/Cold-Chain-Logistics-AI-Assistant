import unittest
from src.db_config import escape, odbc_connection_string

class DbConfigTests(unittest.TestCase):
    def test_delimiters_are_escaped(self):
        self.assertEqual(escape("a};b"),"{a}};b}")
        result=odbc_connection_string("localhost","1433","reader","abc;def}")
        self.assertIn("PWD={abc;def}}};",result)
        self.assertIn("SERVER={localhost,1433};",result)
    def test_invalid_config(self):
        for port in ("0","65536","1;other",""):
            with self.assertRaises(ValueError):
                odbc_connection_string("localhost",port,"reader","pw")
        with self.assertRaises(ValueError):
            odbc_connection_string("localhost","1433","reader",None)
