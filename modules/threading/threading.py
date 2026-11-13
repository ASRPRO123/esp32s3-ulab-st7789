import _thread
import time

_POLL_MS = const(10)

_register_lock = _thread.allocate_lock()
_threads = {}
_name_counter = 0


def _ident():
    return _thread.get_ident()


def _next_name():
    global _name_counter
    _name_counter += 1
    return _name_counter


def _deadline(timeout):
    if timeout is None:
        return None
    return time.ticks_add(time.ticks_ms(), int(timeout * 1000))


def _timed_out(deadline):
    if deadline is None:
        return False
    return time.ticks_diff(time.ticks_ms(), deadline) >= 0


class Lock:
    def __init__(self):
        self._lock = _thread.allocate_lock()

    def acquire(self, blocking=True, timeout=-1):
        return self._lock.acquire(1 if blocking else 0)

    def release(self):
        self._lock.release()

    def locked(self):
        return self._lock.locked()

    def __enter__(self):
        self.acquire()
        return self

    def __exit__(self, exc_type, exc_value, traceback):
        self.release()
        return False


class RLock:
    def __init__(self):
        self._lock = _thread.allocate_lock()
        self._owner = None
        self._count = 0

    def acquire(self, blocking=True, timeout=-1):
        me = _ident()
        if self._owner == me:
            self._count += 1
            return True
        got = self._lock.acquire(1 if blocking else 0)
        if got:
            self._owner = me
            self._count = 1
        return got

    def release(self):
        me = _ident()
        if self._owner != me:
            raise RuntimeError("release of unowned RLock")
        self._count -= 1
        if self._count == 0:
            self._owner = None
            self._lock.release()

    def __enter__(self):
        self.acquire()
        return self

    def __exit__(self, exc_type, exc_value, traceback):
        self.release()
        return False


class Event:
    def __init__(self):
        self._lock = _thread.allocate_lock()
        self._flag = False

    def is_set(self):
        return self._flag

    def set(self):
        self._lock.acquire()
        self._flag = True
        self._lock.release()

    def clear(self):
        self._lock.acquire()
        self._flag = False
        self._lock.release()

    def wait(self, timeout=None):
        if self._flag:
            return True
        deadline = _deadline(timeout)
        while not self._flag:
            if _timed_out(deadline):
                return False
            time.sleep_ms(_POLL_MS)
        return True


class Semaphore:
    def __init__(self, value=1):
        if value < 0:
            raise ValueError("semaphore initial value < 0")
        self._lock = _thread.allocate_lock()
        self._value = value
        self._initial = value

    def acquire(self, blocking=True, timeout=None):
        deadline = _deadline(timeout)
        while True:
            self._lock.acquire()
            if self._value > 0:
                self._value -= 1
                self._lock.release()
                return True
            self._lock.release()
            if not blocking:
                return False
            if _timed_out(deadline):
                return False
            time.sleep_ms(_POLL_MS)

    def release(self, n=1):
        self._lock.acquire()
        self._value += n
        self._lock.release()


class BoundedSemaphore(Semaphore):
    def release(self, n=1):
        self._lock.acquire()
        if self._value + n > self._initial:
            self._lock.release()
            raise ValueError("semaphore released too many times")
        self._value += n
        self._lock.release()


class Thread:
    def __init__(self, group=None, target=None, name=None, args=(), kwargs=None, daemon=None):
        self._target = target
        self._args = tuple(args)
        self._kwargs = dict(kwargs) if kwargs else {}
        self.name = name if name is not None else "Thread-" + str(_next_name())
        self.daemon = daemon if daemon is not None else False
        self._ident = None
        self._started = False
        self._alive = False
        self._finished = Event()

    @property
    def ident(self):
        return self._ident

    @property
    def native_id(self):
        return self._ident

    def getName(self):
        return self.name

    def setName(self, name):
        self.name = name

    def start(self):
        if self._started:
            raise RuntimeError("thread already started")
        self._started = True
        _thread.start_new_thread(self._bootstrap, ())

    def run(self):
        if self._target is not None:
            self._target(*self._args, **self._kwargs)

    def _bootstrap(self):
        self._ident = _ident()
        self._alive = True
        _register_lock.acquire()
        _threads[self._ident] = self
        _register_lock.release()
        try:
            self.run()
        finally:
            self._alive = False
            self._finished.set()
            _register_lock.acquire()
            _threads.pop(self._ident, None)
            _register_lock.release()

    def join(self, timeout=None):
        if not self._started:
            return
        self._finished.wait(timeout)

    def is_alive(self):
        return self._alive


class Timer(Thread):
    def __init__(self, interval, function, args=None, kwargs=None):
        super().__init__(target=function, args=args or (), kwargs=kwargs)
        self.interval = interval
        self._cancel = Event()

    def run(self):
        if not self._cancel.wait(self.interval):
            Thread.run(self)

    def cancel(self):
        self._cancel.set()


class local:
    def __init__(self):
        object.__setattr__(self, "_data", {})

    def __getattr__(self, name):
        d = self._data.get(_ident())
        if d is None or name not in d:
            raise AttributeError(name)
        return d[name]

    def __setattr__(self, name, value):
        if name == "_data":
            object.__setattr__(self, name, value)
        else:
            self._data.setdefault(_ident(), {})[name] = value

    def __delattr__(self, name):
        d = self._data.get(_ident())
        if d is None or name not in d:
            raise AttributeError(name)
        del d[name]


_main = Thread(name="MainThread")
_main._ident = _ident()
_main._alive = True
_register_lock.acquire()
_threads[_main.ident] = _main
_register_lock.release()


def current_thread():
    me = _ident()
    _register_lock.acquire()
    t = _threads.get(me)
    _register_lock.release()
    if t is None:
        t = Thread()
        t._ident = me
        t._alive = True
    return t


def main_thread():
    return _main


def enumerate():
    _register_lock.acquire()
    result = list(_threads.values())
    _register_lock.release()
    return result


def active_count():
    return len(enumerate())


LockType = Lock
get_ident = _thread.get_ident
