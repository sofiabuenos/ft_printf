*This project has been created as part of the 42 curriculum by sobueno.*

<div align="center">

# ft_printf

### My own printf

*A static C library that rebuilds `printf` from scratch: a function with a variable number of arguments, driven by a table of handlers.*

> *After re-implementing 40-odd libc functions for libft, I had one burning question: why stop there? So I rebuilt the one function everybody calls and nobody ever questions.*

![language](https://img.shields.io/badge/language-C-00599C?style=flat-square)
![output](https://img.shields.io/badge/output-libftprintf.a-2ea44f?style=flat-square)
![flags](https://img.shields.io/badge/flags--Wall%20--Wextra%20--Werror-informational?style=flat-square)
![school](https://img.shields.io/badge/42-curriculum-000000?style=flat-square)

</div>

---

## 📑 Table of contents

- [Description](#-description)
- [Instructions](#-instructions)
- [Supported conversions](#-supported-conversions)
- [How it works: algorithm and data structure](#-how-it-works-algorithm-and-data-structure)
- [Technical choices](#-technical-choices)
- [Testing](#-testing)
- [Project structure](#-project-structure)
- [Resources](#-resources)

---

## 📖 Description

**ft_printf** is a project of the 42 common core. The goal is to recode `printf`, the function that prints formatted text, as a library: `libftprintf.a`.

`printf` is special because the number of arguments it takes is **not known when the code is compiled**: it depends on the format string. Writing it teaches how a function can take a variable number of arguments (`<stdarg.h>`), why the type of each argument has to be known at compile time, and how a program that can only call `write` turns numbers and strings into characters.

The library handles these conversions, and returns the number of characters written, like the original:

| Conversion | Prints |
|:---:|---|
| `%c` | a single character |
| `%s` | a string |
| `%p` | a pointer, in hexadecimal |
| `%d` `%i` | a signed decimal integer |
| `%u` | an unsigned decimal integer |
| `%x` `%X` | an unsigned integer in hexadecimal, lowercase or uppercase |
| `%%` | a percent sign |

The bonus (flags and field width) is **not** implemented.

> **Why a static library?** A `.a` file is just an archive of compiled `.o` files, made with `ar`. When a program is linked against it, the linker copies the needed code into the executable at build time, so the program does not depend on the library at run time.

---

## 🚀 Instructions

### Requirements

- `cc` (clang or gcc), `make` and `ar`
- A Unix-like system (developed on macOS, meant to build on the Linux machines of the 42 campus)

### Build

```bash
make
```

This builds `libft/` first, through **its own Makefile**, then compiles the sources of ft_printf with `cc -Wall -Wextra -Werror`, and archives everything into `libftprintf.a` at the root of the repository. The library already contains the libft functions, so a program only needs to link `libftprintf.a`.

| Rule | What it does |
|---|---|
| `make` / `make all` | Builds `libftprintf.a`. Running it again with nothing changed neither recompiles nor re-archives (no relinking). |
| `make clean` | Removes the object files (`.o`), the ones of libft included. |
| `make fclean` | Removes the object files **and** `libftprintf.a` (and cleans libft). |
| `make re` | `fclean` followed by `all`: a clean rebuild. |

The `.o` files are rebuilt whenever their `.c` file **or** `ft_printf.h` changes, and the library is rebuilt whenever a libft source changes.

### Use it in your own program

Include the header and link against the library:

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("%s has %d chars, at %p\n", "hello", 5, "hello");
	ft_printf("printed: %i\n", len);
	return (0);
}
```

```bash
cc -Wall -Wextra -Werror -I. main.c -L. -lftprintf -o demo
./demo
```

`-I.` tells the compiler where `ft_printf.h` is, `-L.` where `libftprintf.a` is, and `-lftprintf` links the library (`libftprintf.a` → `ftprintf`).

---

## 🧾 Supported conversions

Every conversion starts with `%` followed by one letter. The letter decides **which type is read** from the argument list, and how it is printed.

| Spec | Type read with `va_arg` | Output | Notes |
|:---:|---|---|---|
| `%c` | `int` | one character | A `char` is promoted to `int` when passed to a variadic function, so it is read as an `int`. `%c` with `0` writes a null byte and counts it. |
| `%s` | `char *` | the string | `NULL` prints `(null)`. |
| `%p` | `void *` | `0x` followed by the address in lowercase hexadecimal | `NULL` prints `0x0`, as the macOS `printf` does. |
| `%d` `%i` | `int` | signed decimal | `INT_MIN` is handled: `-2147483648`. |
| `%u` | `unsigned int` | unsigned decimal | `-1` prints `4294967295`. |
| `%x` | `unsigned int` | lowercase hexadecimal | `-1` prints `ffffffff`. |
| `%X` | `unsigned int` | uppercase hexadecimal | |
| `%%` | nothing | a `%` | Does not consume an argument. |

**Return value.** The function returns the total number of characters written, exactly like `printf`. The subject does not specify it, but it is compared against the original, so it is checked in every test.

**Outside the subject (undefined behaviour in the C standard).** The original `printf` does not define what happens with a `%` that is not followed by a valid conversion, so this was a design choice:

- `%` followed by a character that is not a conversion (for example `%y`): the `%` is dropped and the character is printed.
- A lone `%` at the very end of the format string: printed as a normal character.
- Flags, width and precision (`%5d`, `%-3s`…) are not supported (they are the bonus).

---

## 🧠 How it works: algorithm and data structure

### 1. Walking the format string

`ft_printf` reads the format string **one character at a time**:

- a normal character is written straight away with `write`;
- a `%` followed by another character takes that character as the **conversion specifier** and hands it to a dispatcher, together with the argument list.

```
ft_printf("a%d!", 42)
   │
   ├─ 'a'         not a '%'                → write it                    (1 char)
   ├─ '%' + 'd'   ft_dispatch(&ap, 'd')    → finds ft_print_int
   │                                         reads the int 42, writes "42"  (2 chars)
   └─ '!'         not a '%'                → write it                    (1 char)

returns 1 + 2 + 1 = 4
```

Every function returns how many characters it wrote, and `ft_printf` adds them up. There is **no buffer**: the subject asks not to reproduce the buffer management of the original.

### 2. The data structure: a dispatch table

The obvious way to choose what to do for each letter is a long chain of `if / else if`. This project replaces it with a **table**: an array where each entry pairs a letter with the function that handles it.

```c
typedef int	(*t_handler)(va_list *, char);

typedef struct s_entry
{
	char		spec;
	t_handler	handler;
}	t_entry;
```

| `spec` | `handler` |
|:---:|---|
| `c` | `ft_print_char` |
| `s` | `ft_print_str` |
| `p` | `ft_print_ptr` |
| `d`, `i` | `ft_print_int` |
| `u`, `x`, `X` | `ft_print_uint` |

The dispatcher walks the table, finds the entry whose `spec` matches the letter, and **calls the function stored in it**.

**Why a table and not `if / else if`:**

- **Adding a conversion touches two places**: a new line in the table and a new function. The dispatcher does not change.
- The decision "which letter does what" is **data**, easy to read in one block, instead of logic spread over many branches.
- Two letters can share a handler (`d` and `i`; `u`, `x` and `X`), with no duplication.

**How the end of the table is found.** The table is a `static const` array called `g_handlers`, local to `ft_printf.c`, and its length is computed with `sizeof(table) / sizeof(table[0])` (the total size divided by the size of one entry). There is no extra "end" entry to maintain, so the loop can never read past the last box.

**Why every handler has the same signature.** A function pointer has a fixed type, so all the functions in the table must be `int f(va_list *, char)`: they receive the argument list and the specifier, and return the number of characters written. Handlers that do not need the specifier ignore it on purpose.

### 3. Why each handler reads its own argument

`va_arg(ap, type)` is a **macro**, not a function: the type is part of the code that the compiler generates, so it **cannot be a variable**. The dispatcher cannot call `va_arg` itself, because it does not know the type until it knows the letter. So the dispatcher only finds the handler, and **each handler calls `va_arg` with the right type**.

### 4. Why the argument list is passed by pointer

`va_arg` **moves a marker** along the list. If a handler received a *copy* of the `va_list`, it would move the copy and the original would stay on the same argument: the next conversion would read the same value again. On the arm64 Mac this was tested and a copy simply did not work; on x86-64 it only works by accident. Passing a `va_list *` and reading with `va_arg(*ap, type)` reaches the original list on every platform.

### 5. Printing numbers in any base

`%d`, `%i`, `%u`, `%x`, `%X` and `%p` all end in one function that writes **an unsigned number in a given base**. The base is just a string of its digits: `"0123456789"` for decimal, `"0123456789abcdef"` for lowercase hexadecimal, `"0123456789ABCDEF"` for uppercase. The length of the string is the base.

The function is **recursive**:

1. If the number has more than one digit in this base (it is `>=` the base), first print everything to its left, which is the number divided by the base.
2. Then print the last digit, which is the remainder.
3. The number of characters returned is the ones printed by the call below **plus** the one written here.

For `123` in base 10:

| Call | Number | Writes | Returns |
|:---:|:---:|:---:|:---:|
| A | 123 | `3` | 3 (the 2 from B, plus its own) |
| B | 12 | `2` | 2 (the 1 from C, plus its own) |
| C | 1 | `1` | 1 |

Each call has its **own** count, and each digit is written, and counted, by exactly one call. There is no array, no `malloc` and no reversal of digits: the order comes from the recursion itself.

### 6. Types and signs

- The core takes an **`unsigned long`**: it fits an `unsigned int` for `%u`, `%x` and `%X`, and it also fits an address for `%p` (a pointer has 64 bits on the target machines, and a 32-bit `unsigned int` would cut it in half).
- **The sign is not the core's job.** `%d` and `%i` read an `int`, write the `-` themselves when the number is negative, and pass the absolute value. This matters for `%x`: `printf("%x", -1)` prints `ffffffff`, because the bits are read as an unsigned number.
- **`INT_MIN`** is the case where negating overflows: `-INT_MIN` does not fit in an `int`. The value is **widened to a `long` before the sign is changed**, so it never overflows.
- `%p` writes `0x` first, then calls the same core with the lowercase hexadecimal base.

---

## 🛠 Technical choices

- **Only `write` and the `stdarg` macros** are used (`va_start`, `va_arg`, `va_end`); `malloc` and `free` appear only inside libft, and ft_printf itself never allocates, so there is nothing to leak.
- **libft is used**, but only for `ft_strlen`. Its sources and its Makefile are copied into `libft/`, as the subject requires, and the project Makefile builds it through **libft's own Makefile**.
- **One file-scope variable, read-only.** The handler table `g_handlers` lives outside any function (the Norm names such variables with `g_`), but it is `static const`: invisible outside `ft_printf.c` and never modified. The dispatcher is a `static` function too.
- **The handlers never copy the `va_list`**: they receive a pointer to the original.
- **The Makefile never relinks.** The libft rule is attached to a target that always runs (`lib-check`, listed in `.PHONY`), so libft decides by itself whether something changed. `libftprintf.a` is only archived again when libft's archive or an object of this project is newer. After building libft, its objects are extracted with `ar x` into a `libft_objs/` folder and archived together with the project's own, so the final library is self-contained. `clean` removes that folder too, so no stale object survives.
- **Written to the 42 Norm** (`norminette`): at most 25 lines per function, at most 5 functions per file, no comments inside function bodies.
- **Return value counted by every function**, so the total is correct even through the recursion.

---

## ✅ Testing

The test programs are **not part of this repository**. While developing, every conversion was compared with the real `printf` from a separate folder, checking **both the printed text and the return value**, on macOS. The cases include:

- the edge values of each type: `INT_MIN`, `INT_MAX`, `0`, `-1`, `UINT_MAX` (`4294967295`);
- `%x` and `%X` of negative numbers and of `0`;
- `%p` of a variable, of a string literal, of `NULL` and of `-1` cast to a pointer, with one and with two `%p` in the same call;
- `%s` with `NULL` and with an empty string, and `%c` with `0`;
- every conversion in a single call, including `%%`;
- a format string with no conversion, and an empty one.

To build and check the library by hand:

```bash
make && make
```

The second `make` must not recompile or re-archive anything.

---

## 🗂 Project structure

```
.
├── Makefile           # builds libft first, then libftprintf.a (all, clean, fclean, re)
├── ft_printf.h        # prototypes, the t_entry table type and the base strings
├── ft_printf.c        # ft_printf and the dispatcher (the table lives here)
├── ft_print_text.c    # handlers for %c and %s
├── ft_print_num.c     # handlers for %d %i %u %x %X %p, and the recursive core
├── libft/             # my libft, with its own Makefile
└── README.md
```

---

## 🔗 Resources

### References

- `man 3 printf`: [man7.org](https://man7.org/linux/man-pages/man3/printf.3.html), the conversions and the return value
- `man 3 stdarg`: [man7.org](https://man7.org/linux/man-pages/man3/stdarg.3.html), the `va_start` / `va_arg` / `va_end` macros
- `man 2 write`: the only function used to produce output
- [cppreference: variadic arguments](https://en.cppreference.com/w/c/variadic): how `<stdarg.h>` works and what is undefined
- [cppreference: `printf` format specification](https://en.cppreference.com/w/c/io/fprintf)
- [GNU Make manual](https://www.gnu.org/software/make/manual/make.html): rules, prerequisites, `.PHONY` and recursive `make`
- [norminette](https://github.com/42School/norminette): the official checker for the 42 Norm

### 🤖 How AI was used

I used **Claude** (Anthropic), through Claude Code, as a study assistant, together with tutor agents that I designed myself (see [My study agents](#-my-study-agents)). It was set up not to hand over solutions, and the logic of every function in this project was written by me.

**What AI helped with**

- **Learning concepts:** explanations of variadic functions and why `va_arg` needs a type known at compile time, why a `va_list` has to be passed by pointer, how a function pointer and a table of them work, recursion and how each call keeps its own variables, unsigned versus signed numbers and two's complement, type promotion of `char` to `int`, and how a Makefile can build another library. It also asked diagnostic questions to check my understanding.
- **Design discussion:** talking through the structure (dispatcher, handlers, one function per family of conversions), always as questions and trade-offs; I made the decisions.
- **Study planning and defense rehearsal:** my *Code Prof* agent read the subject and listed the rules that would make the project fail and the concepts I needed; a bank of questions about my own code (Makefile, dispatch table, variadics, recursion) was prepared with Claude for my *Defesa* agent, and I answer them from memory.
- **Code review:** pointing out the file and line of bugs and compiler errors, step by step, without writing the fix. Examples: a `va_list` passed by value, a wrong operator precedence, a `write` that wrote one byte instead of two, a count that was lost in the recursion. I wrote every fix myself.
- **Tooling and housekeeping:** hints on the Makefile (the libft integration and the no-relink rule); mechanical edits made by Claude on my code: renaming identifiers across the files, renaming the Makefile target, and moving functions unchanged from one file to two. Norm formatting hints (spacing, line length, end-of-file newlines).
- **Verification:** writing throwaway test programs that compare my output and return value with the real `printf`.
- **This README** was drafted by Claude and reviewed by me.

**What AI did not do:** write the implementation of any function in `ft_printf.c`, `ft_print_text.c` or `ft_print_num.c`.

### 🎓 My study agents

42 gives you a subject and no course material, so I designed my own tutors: the idea and what each one should do were mine, and I wrote their instructions in conversation with Claude Code. They run on my own machine and keep their notes in an [Obsidian](https://obsidian.md) vault. None of them is allowed to write the code of a project: their job is to make me understand it well enough to write it, and to defend it.

| Agent | What it does |
|---|---|
| **Code Prof** | Reads a project's subject and lists the rules that would make it fail. Maps the concepts I need, with sources, and asks short diagnostic questions to find out what I already know. Then writes a study plan sized to my deadline. |
| **Escriba** | Turns my raw notes (a scratch file, a photo of my notebook) into organised, linked concept notes. |
| **Defesa** | Reads the code I wrote and asks me, as a demanding peer would, the questions an evaluation could bring up, to find where my code works but I cannot yet explain it. |

If you'd like any of my concept notes, just ask me. I'm happy to share them! (Solutions stay out of it, so everyone gets to do their own learning.)
