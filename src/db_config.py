"""Construct ODBC strings without treating credential punctuation as options."""
def escape(value):
    if not isinstance(value,str) or not value or "\x00" in value:
        raise ValueError("Invalid ODBC value")
    return "{" + value.replace("}", "}}") + "}"

def odbc_connection_string(host, port, user, password):
    if not isinstance(host,str) or not host.strip() or any(c.isspace() or c in ",;{}\\\x00" for c in host):
        raise ValueError("Invalid SQL host")
    if not isinstance(port,str) or len(port)>5 or not port.isascii() or not port.isdecimal() or not 1<=int(port)<=65535:
        raise ValueError("Invalid SQL port")
    return ("DRIVER={ODBC Driver 18 for SQL Server};SERVER=" + escape(host+","+port) +
            ";DATABASE=master;UID="+escape(user)+";PWD="+escape(password)+
            ";Encrypt=no;TrustServerCertificate=yes;")
