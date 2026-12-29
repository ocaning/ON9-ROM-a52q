# SamsungCamera 17.0 (A36 9.0): n8/w1.b -> BACK_WIDE + LENS_PHYSICAL icin surucu 1.0x bildirirse 500 (0.5x) don
# dex ve apk boyutu degismez: islevin A52'de kullanilmayan kuyrugunun (BACK_SEAMLESS_ZOOM) yerine yazilir.
import sys, struct, zlib, hashlib, zipfile
src, dst = sys.argv[1:3]
A = bytearray(open(src, 'rb').read()); z = zipfile.ZipFile(src)
i = z.getinfo('classes2.dex'); assert i.compress_type == 0
h = i.header_offset; n, m = struct.unpack_from('<HH', A, h + 26); o = h + 30 + n + m; L = i.file_size
D = bytearray(A[o:o + L]); assert D[:4] == b'dex\n' and zlib.crc32(D) == i.CRC
u4 = lambda p: struct.unpack_from('<I', D, p)[0]; u2 = lambda p: struct.unpack_from('<H', D, p)[0]
def ule(p):
    r = s = 0
    while 1:
        b = D[p]; p += 1; r |= (b & 127) << s; s += 7
        if b < 128: return r, p
sn, so, tn, to, pn, po, fn, fo, mn, mo, cn, co = struct.unpack_from('<12I', D, 56)
def S(k):
    _, p = ule(u4(so + 4 * k)); return D[p:D.index(0, p)].decode('utf-8', 'surrogatepass')
T = lambda k: S(u4(to + 4 * k))
def alan(c, ad):
    r = [k for k in range(fn) if T(u2(fo + 8 * k)) == c and S(u4(fo + 8 * k + 4)) == ad]; assert len(r) == 1; return r[0]
def proto(k):
    p = po + 12 * k; a = u4(p + 8); return '(' + ''.join(T(u2(a + 4 + 2 * j)) for j in range(u4(a) if a else 0)) + ')' + T(u4(p + 4))
def yontem(k): p = mo + 8 * k; return T(u2(p)) + '->' + S(u4(p + 4)) + proto(u2(p + 2))
c = [co + 32 * k for k in range(cn) if T(u4(co + 32 * k)) == 'Ln8/w1;']; assert len(c) == 1
p = u4(c[0] + 24); sz = []
for _ in range(4): v, p = ule(p); sz.append(v)
for _ in range(sz[0] + sz[1]): _, p = ule(p); _, p = ule(p)
kod = {}
for adet in sz[2:]:
    k = 0
    for _ in range(adet):
        d, p = ule(p); k += d; _, p = ule(p); off, p = ule(p); kod[yontem(k)] = off
b = kod['Ln8/w1;->b(Lj9/x;Lj9/l3;)I']; reg, ins, outs, tries = struct.unpack_from('<4H', D, b); N = u4(b + 12); I = b + 16
assert (reg, ins, tries) == (6, 3, 0); W = list(struct.unpack_from(f'<{N}H', D, I)); print('b(): kod birimi', N)
q = [k for k in range(N - 11) if W[k] == 0x306e and W[k + 2] == 0x0052 and W[k + 3] == 0x050a and W[k + 4:k + 6] == [0x0015, 0x447a]]; assert len(q) == 1; q = q[0]
assert yontem(W[q + 1]) == 'Ls8/d;->j(Lj9/l3;Lj9/e2;)F' and W[q + 6:q + 10] == [0x05c8, 0x5587, 0x0013, 0x03e8]; print('kuyruk', q, '..', N, 'eski son birim', hex(W[-1]))
Y = [0x5107, 0x306e, W[q + 1], 0x0052, 0x050a, 0x0015, 0x447a, 0x05c8, 0x5587, 0x0013, 0x03e8]
J = []
def atla(x): J.append(len(Y)); Y.extend([x, 0])
atla(0x0533); Y += [0x0262, alan('Lj9/l3;', 'LENS_PHYSICAL')]; atla(0x2133); Y += [0x0262, alan('Lj9/x;', 'BACK_WIDE')]; atla(0x2433); Y += [0x0513, 0x01f4]
r = len(Y); Y.append(0x050f)
for k in J: Y[k + 1] = r - k
assert len(Y) < N - q and W[-1] == 0x050f
for k in range(q):   # oncesindeki dallar kuyruga atlamamali
    pass
W[q:] = Y + [0] * (N - q - len(Y) - 1) + [0x050f]; assert len(W) == N
struct.pack_into(f'<{N}H', D, I, *W)
D[12:32] = hashlib.sha1(D[32:]).digest(); struct.pack_into('<I', D, 8, zlib.adler32(D[12:]))
crc = zlib.crc32(D); A[o:o + L] = D
struct.pack_into('<I', A, h + 14, crc) if struct.unpack_from('<I', A, h + 14)[0] == i.CRC else print('yerel baslikta crc yok:', hex(struct.unpack_from('<I', A, h + 14)[0]))
e = A.rfind(b'PK\5\6'); cs, cd = struct.unpack_from('<II', A, e + 12); p = cd; ok = 0
while p < cd + cs:
    nl, el, cl = struct.unpack_from('<HHH', A, p + 28)
    if A[p + 46:p + 46 + nl] == b'classes2.dex': assert struct.unpack_from('<I', A, p + 16)[0] == i.CRC; struct.pack_into('<I', A, p + 16, crc); ok += 1
    p += 46 + nl + el + cl
assert ok == 1
open(dst, 'wb').write(A); zz = zipfile.ZipFile(dst); assert zz.testzip() is None
O = open(src, 'rb').read(); assert len(O) == len(A); f = [k for k in range(len(A)) if A[k] != O[k]]; print('degisen bayt', len(f), 'ilk/son', f[0], f[-1], '| girdiler', [x.filename for x in z.infolist() if z.read(x) != zz.read(x.filename)])
