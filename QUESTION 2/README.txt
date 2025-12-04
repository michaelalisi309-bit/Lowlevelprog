JSON Last Element Parser - ANSI C Implementation
================================================

DESCRIPTION:
This project contains two ANSI C programs that read a JSON file and print the 
last element (Name, age) from an array.

FILES:
------
1. main_simple.c    - Simple implementation with line-by-line parsing
2. main_advanced.c  - Advanced implementation with full file buffering
3. jutxt            - Sample JSON file for testing
4. README.txt       - This file

COMPILATION:
-----------
Windows (using gcc/MinGW):
  gcc -o program1.exe main_simple.c
  gcc -o program2.exe main_advanced.c

Windows (using MSVC):
  cl main_simple.c /Fe:program1.exe
  cl main_advanced.c /Fe:program2.exe

Linux/Unix:
  gcc -o program1 main_simple.c
  gcc -o program2 main_advanced.c

USAGE:
------
Run with default file "jutxt":
  program1.exe
  program2.exe

Run with custom JSON file:
  program1.exe myfile.json
  program2.exe myfile.json

EXPECTED OUTPUT:
---------------
For the sample jutxt file:

Last element in the array:
Name: Alice Williams
age: 28

JSON FILE FORMAT:
----------------
The JSON file should contain an array of objects with "Name" and "age" fields:

[
    {
        "Name": "John Doe",
        "age": 25
    },
    {
        "Name": "Jane Smith",
        "age": 30
    }
]

NOTES:
------
- Both programs are written in ANSI C (C89/C90 standard)
- No external libraries required (uses only standard C library)
- Programs handle various JSON formatting styles
- Error handling included for missing files and invalid data
- Field names are case-sensitive: "Name" and "age"

DIFFERENCES BETWEEN VERSIONS:
----------------------------
main_simple.c:
  - Line-by-line parsing
  - Lower memory usage
  - Good for large files
  - Simpler code structure

main_advanced.c:
  - Loads entire file into memory
  - More robust parsing
  - Better error messages
  - More formatting tolerance

TESTING:
--------
The included "jutxt" file contains 4 sample entries.
The last element should be "Alice Williams, age 28".

You can modify the jutxt file or create your own JSON file to test
with different numbers of elements.

AUTHOR:
-------
Created for Low Level Programming Assignment
