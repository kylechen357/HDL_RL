/*
 * mmio.c — Volatile 32-bit MMIO helper for RISC-V Linux
 * ======================================================
 * Python's mmap/struct generates byte-by-byte stores (sb), which the LiteX
 * CSR bus interprets as broadcast writes (one byte replicated to all 4 bytes).
 * Using a volatile uint32_t pointer forces a single 32-bit sw/lw instruction.
 *
 * Cross-compile for the RISC-V board:
 *   CROSS=<buildroot>/output/host/bin/riscv32-buildroot-linux-gnu-gcc
 *   $CROSS -shared -fPIC -O2 -o mmio.so mmio.c
 *
 * Deploy:
 *   sudo mount /dev/sdb2 /tmp/mnt
 *   sudo cp mmio.so /tmp/mnt/root/
 *   sudo umount /tmp/mnt
 */

#include <stdint.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

static int _fd = -1;
static volatile uint32_t *_map = NULL;

/* Open /dev/mem and map 4 KB page containing phys_base. */
int mmio_open(uint32_t phys_base)
{
    uint32_t base = phys_base & ~0xFFFu;
    _fd = open("/dev/mem", O_RDWR | O_SYNC);
    if (_fd < 0) return -1;
    _map = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, _fd, (off_t)base);
    if (_map == MAP_FAILED) { close(_fd); _fd = -1; return -1; }
    return 0;
}

/* Read 32-bit word at byte offset off (must be word-aligned). */
uint32_t mmio_rd(uint32_t off)
{
    return _map[off >> 2];
}

/* Write 32-bit word at byte offset off (must be word-aligned). */
void mmio_wr(uint32_t off, uint32_t v)
{
    _map[off >> 2] = v;
}

/* Unmap and close. */
void mmio_close(void)
{
    if (_map) { munmap((void *)_map, 4096); _map = NULL; }
    if (_fd >= 0) { close(_fd); _fd = -1; }
}

/*
 * C-level latency benchmark — avoids Python/ctypes call overhead per sample.
 * Runs n full inference round-trips (write obs → start → poll done → read action)
 * and returns average nanoseconds per inference.
 *
 * Register layout (word offsets):
 *   [0]=obs0  [1]=obs1  [2]=obs2  [3]=obs3
 *   [4]=control(start=1)  [5]=status(done=bit0)  [6]=action
 */
uint32_t mmio_bench(int32_t o0, int32_t o1, int32_t o2, int32_t o3, int n)
{
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (int i = 0; i < n; i++) {
        _map[0] = (uint32_t)o0;
        _map[1] = (uint32_t)o1;
        _map[2] = (uint32_t)o2;
        _map[3] = (uint32_t)o3;
        _map[4] = 1;                   /* start */
        while (!(_map[5] & 1u));       /* poll done */
        (void)_map[6];                 /* read action */
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    long ns = (t1.tv_sec  - t0.tv_sec)  * 1000000000L
            + (t1.tv_nsec - t0.tv_nsec);
    return (uint32_t)(ns / n);
}
