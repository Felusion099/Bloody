"""Add the original multi-size Bloody icon to the unsigned Windows CEF launcher."""
import ctypes as c
from ctypes import wintypes as w
from pathlib import Path
import struct

base = Path(__file__).resolve().parent.parent
icon = (base / "assets/bloody.ico").read_bytes()
app = base / "Bloody.exe"
exe = app.read_bytes()
pe = struct.unpack_from("<I", exe, 60)[0]
if exe[pe:pe+4] != b"PE\0\0" or struct.unpack_from("<H",exe,pe+24)[0] != 0x20b:
    raise ValueError("Expected an x64 PE launcher")
if any(struct.unpack_from("<II",exe,pe+24+112+32)):
    raise ValueError("Use the unsigned CEF bootstrap before signing")
dll = c.WinDLL("kernel32", use_last_error=True)
begin = dll.BeginUpdateResourceW
begin.argtypes,begin.restype = [w.LPCWSTR,w.BOOL], w.HANDLE
update = dll.UpdateResourceW
update.argtypes,update.restype = [w.HANDLE,c.c_void_p,c.c_void_p,w.WORD,c.c_void_p,w.DWORD],w.BOOL
end = dll.EndUpdateResourceW
end.argtypes,end.restype = [w.HANDLE,w.BOOL],w.BOOL
zero,kind,count = struct.unpack_from("<HHH",icon)
assert (zero,kind)==(0,1) and count>0
handle = begin(str(app),False)
if not handle:
    raise c.WinError(c.get_last_error())
def put(typ,key,blob):
    if not update(handle,typ,key,0,blob,len(blob)):
        raise c.WinError(c.get_last_error())
try:
    group = icon[:6]
    for n in range(count):
        p = 6+16*n
        length,offset = struct.unpack_from("<II",icon,p+8)
        assert offset+length<=len(icon)
        put(3,101+n,icon[offset:offset+length])
        group += icon[p:p+12]+struct.pack("<H",101+n)
    put(14,1,group)
except BaseException:
    end(handle,True)
    raise
if not end(handle,False):
    raise c.WinError(c.get_last_error())
print(f"Embedded {count} icon sizes in {app.name}")
