## Lox

My implementations of the Lox language, as set out in the book [Crafting Interpreters](https://craftinginterpreters.com/) by Robert Nystrom.

I am primarily going through this as a bit of a break from my C Compiler, and to help grow my understanding of how I should be compiling via Bytecode.  Having a fully working version will be nice though.

I also expect to refactor large parts of this code base post-completion, to both extend the grammar (hello types, maybe, and three state logic), and to remove any quirks of the language I find myself not being a fan of (goodbye closures, probably).  So this will be a bit of a playground for that too.

## Diverging changes or Additions

Added an extra `DEBUG_PRINT_CODE` directive to [debug.h](c/src/debug.h) which toggles the Bytecode Chunk printout prior to interpretation (This is added in Chapter 17 anyway).

Tokens and OpCodes for extra operators / keywords are already added, though no actual logic yet handles them.

## Progress

Java: Started, unlikely to finish (unless I get *really* bored, that is).

C: Chapters 14 through 17 are 'complete', but are quite widely uncommented (lots of this code will change).

## Building

The Java version doesn't come with anything, but you can use `javac` if you want, it should work with any good JDK.

The C version comes with a makefile used to build it, running `make` in the `c` directory should build the executable as `c/bin/lox` (clang is required).

## Docs (for the C version only)

Documentation for the C version are build with Doxygen, and can be built either by running `doxygen` or `make docs` in the `c` directory.  The docs can then be found in `c/docs`.
