#include <sys/stat.h>
#include <unistd.h>

int _close(int file) {
    return -1;
}

int _fstat(int file, struct stat *st) {
    st->st_mode = S_IFCHR;
    return 0;
}

int _getpid(void) {
    return 1;
}

int _isatty(int file) {
    return 1;
}

int _kill(int pid, int sig) {
    return -1;
}

off_t _lseek(int file, off_t offset, int whence) {
    return 0;
}

ssize_t _read(int file, void *ptr, size_t len) {
    return 0;
}
