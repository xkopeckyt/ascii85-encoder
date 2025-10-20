ASCII85 Encoder/Decoder

This is a C project implementing an ASCII85 (Base85) encoder/decoder. It converts binary data to printable ASCII characters (33–117) and vice versa, supporting text-based protocols.


Build Instructions

Install CMake and a C compiler (e.g., gcc or clang).
Create a build directory: mkdir build && cd build
Run: cmake ..
Build: make
Run: ./ascii85 [-e|-d]


Usage

Encoding: Reads binary data from standard input and outputs ASCII85-encoded text.
Example: echo -n "Lore" | ./ascii85 -e outputs _r+Q9\n.
Pads incomplete 4-byte inputs with \0.


Decoding: Reads ASCII85-encoded text (ignoring whitespace) and outputs binary data.
Example: echo -n "T1C#6" | ./ascii85 -d outputs Amet.
Input must be valid ASCII85 (length divisible by 5, characters in range 33–117).


Use Ctrl+D (Linux) or Ctrl+Z (Windows) to signal EOF for interactive input.

Files

ascii85.c: Main source code for encoding/decoding.
CMakeLists.txt: Build configuration.
