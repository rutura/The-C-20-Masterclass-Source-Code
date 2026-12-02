# Chapter 8 Quiz - Intro to Assembly

20 multiple-choice questions covering **Chapter 8 (Intro to Assembly)**: memory and
the CPU, virtual addresses, how a variable, an `if`, a loop, a function call, a
reference, `inline`/`constexpr` and recursion look in assembly, and how to read it in
Compiler Explorer. Each question is followed immediately
by its correct answer and a short explanation.

---

### 1. A CPU is described as "64-bit". What does that number describe?

A. How many bytes one memory address names
B. The width of an address (and of the main registers), not the size of the byte it points to
C. The size of the RAM the computer must have
D. How many instructions run per second

**Answer: B** - every address names exactly one byte, on 32-bit and 64-bit CPUs alike. The "bits" are how wide the number that holds the address is, so a wider address can name more bytes.

### 2. How big is `1 GiB`?

A. 1,000,000,000 bytes
B. 1,000,000 bytes
C. 1,073,741,824 bytes, which is 2^30
D. 8,589,934,592 bytes

**Answer: C** - a gibibyte is a power of two (2^30). A gigabyte (`GB`) is the power-of-ten unit, exactly 10^9 bytes, about 7.4% smaller.

### 3. Two different running programs both use the address `0x00007F0000001000`. What happens?

A. The second program crashes, because the address is taken
B. They write over each other's data
C. Nothing odd: each program's addresses are virtual and are translated through its own private mapping, so they land on different physical bytes
D. The operating system refuses to start the second program

**Answer: C** - this is virtual memory. It is also why one program cannot corrupt another's memory just by guessing an address.

### 4. What is `_start`?

A. The first line of your `main` function
B. A function you must declare before using `main`
C. A C++ keyword
D. The program's real entry point: a little startup code that sets things up and then calls `main`

**Answer: D** - the operating system jumps to `_start`, not to `main`. The startup code is linked in for you (part of the C runtime), and the stack is already partly in use when `main` begins.

### 5. What does the register `rsp` hold?

A. The address of the current top of the stack
B. The result of the last function call
C. The size of the stack in bytes
D. The address of the next instruction to run

**Answer: A** - `rsp` is the stack pointer. (The address of the next instruction is held by `rip`, and results come back in `rax`.)

### 6. The same C++ function is compiled once for x86-64 and once for ARM64. What do you expect?

A. Identical assembly, since the C++ is the same
B. Different assembly, because assembly belongs to one specific CPU family
C. The ARM64 version will not compile
D. The x86-64 version will be faster by definition

**Answer: B** - assembly is the language of one instruction set, not of C++. The meaning of the program is the same, but the instructions and registers differ.

### 7. In a `-O0` listing you see `mov DWORD PTR [rbp-4], 5`. What C++ is this most likely to be?

A. A function call
B. A local `int` variable being given the value 5
C. An `if` statement
D. A reference being created

**Answer: B** - an `int` is 4 bytes (`DWORD`), living at an address a fixed distance below `rbp`. At `-O0`, a variable is just a named place in memory, and the `mov` stores the value there.

### 8. An `if (x > 0) { ... }` is compiled to `cmp` followed by `jle skip`. Why `jle` ("jump if less or equal"), when the C++ said `>`?

A. The compiler made a mistake
B. The jump goes over the body, so it is taken when the condition is FALSE
C. `jle` is the only jump instruction on x86-64
D. Because `x` is a signed variable

**Answer: B** - the body sits right after the `jle`, so the code falls straight into it when the condition holds. The jump exists only to skip the body when the condition does not hold, which is why it tests the opposite.

### 9. How does a `while` or `for` loop look in assembly?

A. A special `loop` keyword the CPU provides
B. A copy of the body repeated many times
C. A conditional jump out of the loop, plus a jump backwards to the top
D. A call to a library function

**Answer: C** - a loop is a jump backwards. Test the condition, leave with a forward jump when it fails, otherwise run the body and jump back to the test.

### 10. What do `call` and `ret` do?

A. `call` pushes the address to come back to and jumps to the function. `ret` pops that address and jumps to it
B. `call` copies the function into the caller
C. `ret` ends the whole program
D. They are the same instruction written two ways

**Answer: A** - the return address on the stack is what lets a function return to wherever it was called from, which is also why the same function can be called from many places.

### 11. On Linux with GCC or Clang, `int add(int a, int b)` is called with `add(25, 7)`. Where does the callee find the arguments, and where does it put the answer?

A. Both arguments on the stack, the answer on the stack
B. `ecx` and `edx`, the answer in `ebx`
C. `edi` and `esi`, the answer in `eax`
D. `eax` and `ebx`, the answer in `ecx`

**Answer: C** - the System V convention hands out `rdi`, `rsi`, `rdx`, `rcx`, `r8`, `r9` for the first six integer arguments and uses `rax` for the result. (MSVC on Windows has its own convention, starting with `rcx` and `rdx`.)

### 12. What is the assembly-level difference between `void f(int n)` and `void f(int& n)`?

A. None, a reference is only a naming convention
B. The reference version copies `n` twice
C. The reference version must run at `-O0`
D. The reference version receives the ADDRESS of the caller's `int` and follows it each time `n` is used

**Answer: D** - a reference is a hidden pointer. That is how a write through it reaches the caller's variable, where the by-value parameter changes only the function's own copy.

### 13. With `-O2`, a call `cube(3)` to an `inline` function `cube` compiles to `mov eax, 27`. What does that tell you?

A. The compiler pasted the body in and even computed the answer, so there is no call left to see
B. The program is wrong, because `3` appears nowhere
C. `inline` made the function slower
D. The compiler did the math at run time, very fast

**Answer: A** - once the call is gone there is nothing to call. `inline` is a request the optimiser can honour, and with a constant argument, it can fold the arithmetic away as well.

### 14. What does `constexpr` change about a call such as `square_ce(9)` that has literal arguments?

A. The function is always slower at run time
B. The result can be computed while compiling, so only the finished number appears in the program
C. The function can no longer be called from `main`
D. The function is placed on the stack

**Answer: B** - when the arguments are known at compile time, a `constexpr` function can be evaluated by the compiler, and the program contains just the answer.

### 15. What is the sign that a function is recursive, when you look at its assembly?

A. It contains a `jmp`
B. It uses the `rbp` register
C. It never contains `ret`
D. It contains a `call` to its own name

**Answer: D** - each such call pushes a fresh return address and a fresh frame onto the stack, which is also why runaway recursion eventually runs out of stack.

### 16. In Compiler Explorer you compile the same function twice, once with `-O0` and once with `-O2`. Which description fits best?

A. Both listings are identical, because the C++ is the same
B. `-O0` is faster, because it does less work
C. `-O0` follows your C++ line by line, with every variable stored on the stack. `-O2` lets the compiler rearrange, shrink or remove code
D. `-O2` produces ARM64 assembly instead of x86-64

**Answer: C** - `-O0` is the "do not get clever" setting, which is why it is used all chapter to match the C++ with the assembly. With `-O2`, the compiler may keep values in registers, inline calls, and compute constants itself.

### 17. Which instructions do you expect to find at the very start and the very end of an ordinary `-O0` function on x86-64?

A. `push rbp` and `mov rbp, rsp` at the start, `pop rbp` and `ret` at the end
B. `call main` at the start, `jmp _start` at the end
C. `cmp` at the start, `jle` at the end
D. `ret` at the start, `push rbp` at the end

**Answer: A** - the function saves the caller's `rbp`, makes `rbp` point at its own frame, and at the end restores `rbp` and returns. This is the shape of every function body you saw in the chapter.

### 18. In Compiler Explorer, you hover over a line of your C++ in the left pane. What happens in the right pane?

A. The line is compiled again with `-O2`
B. The assembly is translated to ARM64
C. The program runs, and its output is shown
D. The assembly lines that came from that C++ line light up

**Answer: D** - this is how you connect a line of C++ to the instructions it became. It works best at `-O0`, where each C++ line maps to a handful of nearby instructions.

### 19. In Compiler Explorer, with the options box set to `-O2`, you compile `int square(int n) { return n * n; }` and `int main() { return square(7); }`. What do you expect to see for `main`?

A. `call square(int)` followed by `ret`
B. `mov eax, 49` followed by `ret`
C. A loop that runs 7 times
D. Nothing at all, `main` is removed

**Answer: B** - with optimization on, the compiler inlines `square` and computes `7 * 7` itself, so only the answer remains. This is the same "the call disappears" effect as in 8.9.

### 20. A function takes `int& n`, and its listing starts with `mov QWORD PTR [rbp-8], rdi`. What do `QWORD` and `rdi` (not `edi`) tell you?

A. The value stored is 8 bytes wide: an address, not an `int`
B. The `int` was promoted to a `long`
C. The function is recursive
D. The compiler ran out of 32-bit registers

**Answer: A** - an `int` is 4 bytes (`DWORD`, `edi`), but an address on a 64-bit machine is 8 bytes (`QWORD`, `rdi`). That is the sign of a reference: the function receives where the caller's `int` lives, and follows it on every use.
