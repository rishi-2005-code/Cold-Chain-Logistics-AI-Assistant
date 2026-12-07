"""Construct ODBC strings without treating credential punctuation as options."""
def escape(value):
    if not isinstance(value,str) or not value or "\x00" in value:
        raise ValueError("Invalid ODBC value")
    return "{" + value.replace("}", "}}") + "}"

def odbc_connection_string(host, port, user, password):
    if not isinstance(port,str) or not port.isascii() or not port.isdecimal() or not 1<=int(port)<=65535:
        raise ValueError("Invalid SQL port")
    return ("DRIVER={ODBC Driver 18 for SQL Server};SERVER=" + escape(host+","+port) +
            ";DATABASE=master;UID="+escape(user)+";PWD="+escape(password)+
            ";Encrypt=no;TrustServerCertificate=yes;")
