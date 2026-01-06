# LibMUPPET
This is my C utilities package. It's an effort to bring together every
little multi-purpose tool I have developed from previous C projects. I am
also making an effort to keep this library C99-compatible and targeting
POSIX.1-2008. Licensed under GNU LGPL v2.1.

MUPPET stands for Martandr's Utility Package of Precariously Engineered
Thingamabobs. Yes, I love backronyms.

## What's Included
So far the following has been incorporated into this library:
- Arena Allocator (Tsoding-style)

## Compilation
Just download this repository and run `make release`. You should then have
`libmuppet.a` under the `build` directory. Then just use the headers provided
in the `include` directory and link to the library using `-lmuppet`. You may
need to additionally specify the path to the library during compilation of
your code using `-L<path>`.
