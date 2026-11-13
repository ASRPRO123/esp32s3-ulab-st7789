import os

_CHUNK = 4096


def _join(a, b):
    if a in ("", "/", None):
        return b
    return a.rstrip("/") + "/" + b


def _isdir(path):
    try:
        return os.stat(path)[0] & 0o170000 == 0o040000
    except OSError:
        return False


def copyfileobj(fsrc, fdst, length=_CHUNK):
    while True:
        buf = fsrc.read(length)
        if not buf:
            break
        fdst.write(buf)


def copyfile(src, dst):
    with open(src, "rb") as fsrc:
        with open(dst, "wb") as fdst:
            copyfileobj(fsrc, fdst)
    return dst


def copy(src, dst):
    if _isdir(dst):
        dst = _join(dst, src.rsplit("/", 1)[-1])
    copyfile(src, dst)
    return dst


def makedirs(path, exist_ok=False):
    parts = [p for p in path.split("/") if p]
    cur = "" if path.startswith("/") else "."
    for p in parts:
        cur = _join(cur, p) if cur != "." else p
        try:
            os.mkdir(cur)
        except OSError:
            if not exist_ok or not _isdir(cur):
                raise


def copytree(src, dst, symlinks=False):
    makedirs(dst, exist_ok=True)
    for name in os.listdir(src):
        s = _join(src, name)
        d = _join(dst, name)
        if _isdir(s):
            copytree(s, d, symlinks)
        else:
            copyfile(s, d)
    return dst


def rmtree(path):
    if _isdir(path):
        for name in os.listdir(path):
            p = _join(path, name)
            rmtree(p)
        os.rmdir(path)
    else:
        os.remove(path)


def move(src, dst):
    if _isdir(dst):
        dst = _join(dst, src.rsplit("/", 1)[-1])
    try:
        os.rename(src, dst)
    except OSError:
        if _isdir(src):
            copytree(src, dst)
            rmtree(src)
        else:
            copyfile(src, dst)
            os.remove(src)
    return dst
