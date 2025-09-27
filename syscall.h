#ifndef SYSCALL_H_
#define SYSCALL_H_

// Use extern "C" to prevent C++ name mangling on these function names.
extern "C" {
    long syscall(long syscall_number, ...);
}

#endif // SYSCALL_H_