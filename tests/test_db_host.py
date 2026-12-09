import unittest
from src.db_config import odbc_connection_string

class HostTests(unittest.TestCase):
    def test_bad_host_and_port(self):
        for host in (None,""," ","host,1433","host;other=x","host\n","host\\instance"):
            with self.subTest(host=host),self.assertRaises(ValueError):
                odbc_connection_string(host,"1433","user","password")
        with self.assertRaises(ValueError):
            odbc_connection_string("localhost","9"*5000,"user","password")
    def test_dns_and_ipv4(self):
        for host in ("db.example.test","127.0.0.1"):
            self.assertIn("SERVER={"+host+",1433};",odbc_connection_string(host,"1433","reader","secret"))
