// ===================================================================
//  8.2 Memory and the CPU - NO CODE LECTURE
// ===================================================================
//
// This lecture is CONCEPTS ONLY. There is nothing to type, build or
// run here - this file exists only to keep the same initial/final
// folder structure as every other lecture in the course.
//
// Everything for this lecture lives in NOTES.md, section 8.2:
//
//   - memory (RAM) as a street of numbered mailboxes: every address
//     names exactly ONE byte
//   - what "32-bit" and "64-bit" actually describe: the width of an
//     address (2^32 bytes = 4 GiB; real x86-64 wires up 48 bits =
//     256 TiB)
//   - KiB/MiB/GiB (powers of 2) vs. kB/MB/GB (powers of 10)
//   - virtual memory: every program gets its own private address
//     space, translated to physical RAM by the CPU + operating system
//   - the layout of one process's address space: text, data, heap,
//     stack
//   - the CPU and its registers - and the four names for the widths
//     of one register: rax / eax / ax / al
//   - every instruction does one of three things: move, compute, jump
//
// The next lecture (8.3) is where we start reading real assembly.

int main() {
    return 0;
}
