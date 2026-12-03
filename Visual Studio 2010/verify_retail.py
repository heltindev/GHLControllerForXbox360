"""Reject the previous Devkit-encrypted delivery and verify the RGH DLL format."""
from pathlib import Path
import hashlib,json,struct,sys
p=Path(sys.argv[1]);b=p.read_bytes()
u32=lambda off:struct.unpack_from('>I',b,off)[0]
assert b[:4]==b'XEX2' and u32(4)==0xA, 'Not a title-exporting system DLL'
headers={u32(24+i*8):u32(28+i*8) for i in range(u32(20))}
encryption,compression=struct.unpack_from('>HH',b,headers[0x3ff]+4)
assert encryption==0 and compression in (0,1), 'Retail output must be unencrypted, without LZX compression'
assert b[u32(8):u32(8)+2]==b'MZ', 'The base image is not plaintext PE data'
assert headers[0x10201]==0x91e00000, 'Unexpected system module base'
result=dict(build='r6-two-buttons',file=str(p.resolve()),sha256=hashlib.sha256(b).hexdigest(),
            encryption=encryption,compression=compression,module_flags=hex(u32(4)),size=len(b))
Path('build/retail-verification.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
print('PASS: Retail inspection, unencrypted system DLL, load address, module flags')
